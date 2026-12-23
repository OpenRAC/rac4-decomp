/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Node {
    long len;
    u8 *data;
    s32 fC;
    s32 tag;
    u8 flags;
    u8 hdrlen;
    u8 f16;
    u8 f17;
    struct Node *parent;
    struct Node *next;
    struct Node *child;
    s32 f24;
} Node;
typedef struct NodeStack {
    u32 count;
    u32 cap;
    Node *nodes;
    s32 flags;
} NodeStack;
extern s32 func_L00_00553F60(NodeStack *, s32 *);
typedef struct C {
    u8 pad0[8];
    NodeStack stk;
    u8 pad18[0x30];
    unsigned long regs[16];
    s32 (*cb)(struct C *, s32, unsigned long *, unsigned long, unsigned long, unsigned long);
    s32 cbarg;
    s32 cur;
    s32 append;
    Node *node;
} C;
extern u8 D_004B09E0[];
extern u8 D_004B09E8[];
extern void func_L00_005535D0(void *, s32, s32, u8 *, s32, s32, s32);
extern s32 func_L00_00554480(Node *, long, u8 *);
extern void func_L00_00554250(Node *, s32);
extern s32 func_L00_00554010(Node *, Node *);
extern void func_L00_00553FE8(Node *, Node *);

/* Script opcode handler that builds the output tree: it takes a free node (or the current one,
 * with bit 3 of op), then op 0 calls the host callback, op 1 calls it for a value and strips a
 * leading sign byte, op 2 sets the node from register values, op 3 sets an integer, op 4 sets a
 * one byte boolean (D_004B09E0 or D_004B09E8), op 8 sets the tag and flags and op 9 sets the
 * length. The node is linked after the previous one, as a child or sibling.
 * Parameters: ctx the VM, op, ra, rb, rc the operands (each a literal or a register). Returns 0
 * or an error. */
s32 func_L00_00553990(C *ctx, s32 op, s32 ra, s32 rb, s32 rc) {
    unsigned long a, b, c;
    s32 idx;
    s32 ret;
    s32 keep;
    Node *node;
    u8 *str;

    a = (ra & 0x80) ? *(unsigned long *)((u8 *)ctx + (ra & 0xF) * 8 + 0x48) : ra;
    b = (rb & 0x80) ? *(unsigned long *)((u8 *)ctx + (rb & 0xF) * 8 + 0x48) : rb;
    c = (rc & 0x80) ? *(unsigned long *)((u8 *)ctx + (rc & 0xF) * 8 + 0x48) : rc;
    keep = op & 8;
    if (!keep) {
        ret = func_L00_00553F60(&ctx->stk, &idx);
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
            func_L00_00554250(node, 0);
        }
        break;
    case 2:
        func_L00_005535D0(node, a, b, 0, 0, c, 0);
        break;
    case 3:
        func_L00_00554480(node, a, 0);
        break;
    case 4:
        if (a != 0) {
            str = D_004B09E0;
        } else {
            str = D_004B09E8;
        }
        func_L00_005535D0(node, 0, 1, str, 1, 0, 0);
        return 0;
    case 8:
        node->tag = a;
        node->flags = (b & 0xC0) | (c & 0x2F);
        return 0;
    case 9:
        func_L00_00554250(node, a);
        return 0;
    default:
        return 3;
    }
    if (!keep) {
        if (ctx->cur >= 0) {
            Node *prev = &ctx->stk.nodes[ctx->cur];
            if (ctx->append) {
                func_L00_00554010(prev, node);
            } else {
                func_L00_00553FE8(prev, node);
            }
        }
        ctx->append = 0;
        ctx->cur = idx;
    }
    return 0;
}
