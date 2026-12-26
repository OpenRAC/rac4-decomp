/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct ScriptNode {
    long len;
    u8 *data;
    s32 fC;
    s32 tag;
    u8 flags;
    u8 hdrlen;
    u8 f16;
    u8 f17;
    struct ScriptNode *parent;
    struct ScriptNode *next;
    struct ScriptNode *child;
    s32 f24;
} ScriptNode;
typedef struct NodeStack {
    u32 count;
    u32 cap;
    ScriptNode *nodes;
    s32 flags;
} NodeStack;
extern s32 ber_node_alloc(NodeStack *, s32 *);
typedef struct ScriptVm {
    u8 pad0[8];
    NodeStack stk;
    u8 pad18[0x30];
    unsigned long regs[16];
    s32 (*cb)(struct ScriptVm *, s32, unsigned long *, unsigned long, unsigned long, unsigned long);
    s32 cbarg;
    s32 cur;
    s32 append;
    ScriptNode *node;
} ScriptVm;
extern u8 ber_boolean_true[];
extern u8 ber_boolean_false[];
extern void ber_node_set(void *, s32, s32, u8 *, s32, s32, s32);
extern s32 ber_node_set_integer(ScriptNode *, long, u8 *);
extern void ber_node_set_unused_bits(ScriptNode *, s32);
extern s32 ber_node_add_child(ScriptNode *, ScriptNode *);
extern void ber_node_insert_after(ScriptNode *, ScriptNode *);

/* Script instruction that builds the output tree on a new node, or the current one when bit 3 of
   op is set: it sets content from the host, an integer, a boolean, a tag or unused bits, then
   links the node. Returns 0 or an error. */
/* Script opcode handler that builds the output tree: it takes a free node (or the current one,
 * with bit 3 of op), then op 0 calls the host callback, op 1 calls it for a value and strips a
 * leading sign byte, op 2 sets the node from register values, op 3 sets an integer, op 4 sets a
 * one byte boolean (`ber_boolean_true` or `ber_boolean_false`), op 8 sets the tag and flags and op 9 sets the
 * length. The node is linked after the previous one, as a child or sibling.
 * Parameters: ctx the VM, op, ra, rb, rc the operands (each a literal or a register). Returns 0
 * or an error. */
s32 script_vm_op_build(ScriptVm *ctx, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    unsigned long a, b, c;
    s32 idx;
    s32 ret;
    s32 use_current;
    ScriptNode *node;
    u8 *content;

    a = (operand1 & 0x80) ? *(unsigned long *)((u8 *)ctx + (operand1 & 0xF) * 8 + 0x48) : operand1;
    b = (operand2 & 0x80) ? *(unsigned long *)((u8 *)ctx + (operand2 & 0xF) * 8 + 0x48) : operand2;
    c = (operand3 & 0x80) ? *(unsigned long *)((u8 *)ctx + (operand3 & 0xF) * 8 + 0x48) : operand3;
    use_current = op & 8;
    if (!use_current) {
        ret = ber_node_alloc(&ctx->stk, &idx);
        if (ret != 0) {
            return ret;
        }
        node = &ctx->stk.nodes[idx];
    } else {
        if (ctx->cur < 0) {
            return 2;
        }
        node = &ctx->stk.nodes[ctx->cur];
    }
    switch (op) {
    case 0:
        ctx->node = node;
        if (ctx->cb == 0) {
            return 4;
        }
        ctx->cb(ctx, ctx->cbarg, ctx->regs, a, b, c);
        break;
    case 1:
        ctx->node = node;
        if (ctx->cb == 0) {
            return 4;
        }
        ctx->cb(ctx, ctx->cbarg, ctx->regs, 2, a, b);
        if (node->len != 0 && (node->data[0] & 0x80)) {
            ber_node_set_unused_bits(node, 0);
        }
        break;
    case 2:
        ber_node_set(node, a, b, 0, 0, c, 0);
        break;
    case 3:
        ber_node_set_integer(node, a, 0);
        break;
    case 4:
        if (a != 0) {
            content = ber_boolean_true;
        } else {
            content = ber_boolean_false;
        }
        ber_node_set(node, 0, 1, content, 1, 0, 0);
        return 0;
    case 8:
        node->tag = a;
        node->flags = (b & 0xC0) | (c & 0x2F);
        return 0;
    case 9:
        ber_node_set_unused_bits(node, a);
        return 0;
    default:
        return 3;
    }
    if (!use_current) {
        if (ctx->cur >= 0) {
            ScriptNode *prev = &ctx->stk.nodes[ctx->cur];
            if (ctx->append) {
                ber_node_add_child(prev, node);
            } else {
                ber_node_insert_after(prev, node);
            }
        }
        ctx->append = 0;
        ctx->cur = idx;
    }
    return 0;
}
