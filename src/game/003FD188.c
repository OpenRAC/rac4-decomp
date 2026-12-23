/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4B68 (src/levels/39_multiplayer_menu/L39_004F48B8.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_003FE8B0(void *, void *, s32);
extern void func_00403330(void *, void *, s32);
extern s32 func_003FE6F0(void *, void *, void *);

/* Creates a 4-byte parameter: copies four bytes from src into a new pool buffer and registers it in the context under key.
 * Parameters: key, ctx (pool context), src. Returns 0 or an error code from the allocator or the entry list. */
s32 func_003FD188(void *key, void *ctx, void *src) {
    void *buf;
    s32 err = func_003FE8B0(ctx, &buf, 4);
    if (err == 0) {
        func_00403330(buf, src, 4);
        err = func_003FE6F0(ctx, key, buf);
    }
    return err;
}
