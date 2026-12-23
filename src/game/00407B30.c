/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE6F0(void *, void *, void *);

/* Checks an algorithm parameter triple (first at most 0x10, second at most 0xFF, third exactly
 * 0x40; error 0x21D otherwise), copies it into a new 12-byte pool record and adds it as an entry
 * of the context.
 * Parameters: arg0 the entry key, arg1 the context, arg2 the triple. */
s32 func_00407B30(void *key, void *ctx, u32 *params) {
    u32 *rec;
    s32 r;
    if (params[0] > 0x10 || params[1] > 0xFF || params[2] != 0x40) {
        return 0x21D;
    }
    r = func_003FE8B0(ctx, &rec, 0x10);
    if (r != 0) {
        return r;
    }
    rec[0] = params[0];
    rec[1] = params[1];
    rec[2] = params[2];
    return func_003FE6F0(ctx, key, rec);
}
