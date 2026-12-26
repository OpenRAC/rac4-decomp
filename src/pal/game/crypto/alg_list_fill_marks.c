/* cflags: @ee296 @eeas -O2 -G0 -fno-strength-reduce */
/* C adapted from OpenRAC/rac3-decomp func_L39_00508690. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { void *type; u8 pad4[0xC]; void *data; } Item;
typedef struct { u8 pad0[0x10]; s32 *data; } Inner;
typedef struct { u8 pad0[0x10]; Inner *inner; } Ctx;
extern u8 alg_pool_owner_type[];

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
