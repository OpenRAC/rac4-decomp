/* cflags: @ee296 @eeas -O2 -G0 -fno-strength-reduce */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { void *type; u8 pad4[0xC]; void *data; } Item;
typedef struct { u8 pad0[0x10]; s32 *data; } Inner;
typedef struct { u8 pad0[0x10]; Inner *inner; } Ctx;
extern u8 alg_pool_owner_type[];

/* Fill the table of ctx, n entries with the last two set to -1, from the item of type `alg_pool_owner_type`
 * in the null-terminated list items: copy the marks that are 1, leaving out one position after
 * each item of the given type. Return zero. */
s32 alg_list_fill_marks(Ctx *ctx, s32 n, Item **items, void *type) {
    s32 *dst;
    s32 *src;
    Item *p;
    s32 i, j;

    dst = ctx->inner->data;
    dst[n - 1] = dst[n - 2] = -1;
    i = 0;
    for (;;) {
        p = items[i];
        i++;
        if (p == 0) {
            return 0;
        }
        if (p->type == alg_pool_owner_type) {
            i = 0;
            j = 0;
            src = ((Inner *)p->data)->data;
            goto test;
        }
    }
body:
    if (src[i] == 1) {
        dst[j] = src[i];
    }
    i++;
    j++;
    if (items[i]->type == type) {
        j++;
    }
test:
    if (src[i] != -1) {
        goto body;
    }
    return 0;
}
