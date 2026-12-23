/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4BE8 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE928(void *, s32 *, s32, s32);
extern s32 func_003FE6F0(void *, void *, void *);

/* Creates a byte-string parameter: src is a pointer and length pair. The bytes are copied into a pool buffer and the length is stored in the second word of the new 8-byte record, which is registered under key.
 * Parameters: key, ctx (pool context), src (pointer, length). Returns 0 or an error code. */
s32 func_003FD208(void *key, void *ctx, s32 *src) {
    s32 *buf;
    s32 err = func_003FE8B0(ctx, &buf, 8);
    if (err != 0) {
        return err;
    }
    err = func_003FE928(ctx, buf, src[0], src[1]);
    if (err != 0) {
        return err;
    }
    buf[1] = src[1];
    return func_003FE6F0(ctx, key, buf);
}
