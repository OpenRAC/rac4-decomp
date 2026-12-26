/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 crypto_pool_alloc(void *, void *, s32);
extern s32 entry_list_append(void *, void *, void *);

/* Checks an algorithm parameter triple (first at most 0x10, second at most 0xFF, third exactly
 * 0x40; error 0x21D otherwise), copies it into a new 12-byte pool record and adds it as an entry
 * of the context.
 * Parameters: arg0 the entry key, arg1 the context, arg2 the triple. */
s32 alg_register_params(void *key, void *ctx, u32 *params) {
    u32 *rec;
    s32 r;
    if (params[0] > 0x10 || params[1] > 0xFF || params[2] != 0x40) {
        return 0x21D;
    }
    r = crypto_pool_alloc(ctx, &rec, 0x10);
    if (r != 0) {
        return r;
    }
    rec[0] = params[0];
    rec[1] = params[1];
    rec[2] = params[2];
    return entry_list_append(ctx, key, rec);
}
