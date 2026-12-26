/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "menu_node_pool.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct MenuRuntime MenuRuntime;
struct MenuRuntime {
    u8 pad00[8];
    MenuNodePool pool;
    u8 pad18[0x48 - 0x18];
    s64 regs[16];
    s32 (*callback)(MenuRuntime *, s32, s64 *, s64, s64, s64);
    s32 user;
    s32 current;
    s32 child;
    MenuNode *active;
};

extern s32 ber_node_alloc(MenuNodePool *, u32 *);
extern void ber_node_set(u8 *, u32, u32, const void *, u32, u32, u32);
extern s32 ber_node_set_integer(MenuNode *, s64, u8 *);
extern void ber_node_set_unused_bits(MenuNode *, s32);
extern s32 ber_node_add_child(u8 *, u8 *);
extern void ber_node_insert_after(MenuNode *, MenuNode *);
extern u8 ber_boolean_true[];
extern u8 ber_boolean_false[];

/* Script instruction that builds the output tree on a new node, or the current one when bit 3 of
   op is set: it sets content from the host, an integer, a boolean, a tag or unused bits, then
   links the node. Returns 0 or an error. */
s32 script_vm_op_build(MenuRuntime *ctx, s32 op, s32 a, s32 b, s32 c)
{
    s64 x, y, z;
    u32 index;
    MenuNode *node;
    s32 result;

    x = (a & 0x80) ? *(ctx->regs + (a & 15)) : a;
    y = (b & 0x80) ? *(ctx->regs + (b & 15)) : b;
    z = (c & 0x80) ? *(ctx->regs + (c & 15)) : c;

    if (!(op & 8)) {
        result = ber_node_alloc(&ctx->pool, &index);
        if (result != 0) {
            return result;
        }
        node = &ctx->pool.nodes[index];
    } else {
        if (ctx->current < 0) {
            return 2;
        }
        node = &ctx->pool.nodes[ctx->current];
    }

    switch (op) {
    case 0:
        ctx->active = node;
        if (!ctx->callback) {
            return 4;
        }
        ctx->callback(ctx, ctx->user, ctx->regs, x, y, z);
        break;
    case 1:
        ctx->active = node;
        if (!ctx->callback) {
            return 4;
        }
        ctx->callback(ctx, ctx->user, ctx->regs, 2, x, y);
        if (*(u64 *)node && (*(u8 *)node->data & 0x80)) {
            ber_node_set_unused_bits(node, 0);
        }
        break;
    case 2:
        ber_node_set((u8 *)node, x, y, NULL, 0, z, 0);
        break;
    case 3:
        ber_node_set_integer(node, x, NULL);
        break;
    case 4:
        ber_node_set((u8 *)node, 0, 1, x ? ber_boolean_true : ber_boolean_false, 1, 0, 0);
        return 0;
    case 8:
        node->type = (s32)x;
        node->flags = (y & 0xC0) | (z & 0x2F);
        return 0;
    case 9:
        ber_node_set_unused_bits(node, (s32)x);
        return 0;
    default:
        return 3;
    }

    if (!(op & 8)) {
        if (ctx->current >= 0) {
            MenuNode *current = &ctx->pool.nodes[ctx->current];

            if (ctx->child) {
                ber_node_add_child((u8 *)current, (u8 *)node);
            } else {
                ber_node_insert_after(current, node);
            }
        }
        ctx->child = 0;
        ctx->current = index;
    }
    return 0;
}
