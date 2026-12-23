/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F4C98 (src/levels/39_multiplayer_menu/L39_004F4C98.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE6F0(void *, void *, void *);

/* Creates a 4-byte parameter holding a size. The value must be at most 0x400, otherwise 0x201 is returned.
 * Parameters: key, ctx (pool context), size (pointer to the value). Returns 0 or an error code. */
s32 func_003FD2B8(void *key, void *ctx, u32 *size) {
    u32 *value;
    s32 err;

    if (*size > 0x400) {
        return 0x201;
    }
    err = func_003FE8B0(ctx, &value, 4);
    if (err != 0) {
        return err;
    }
    *value = *size;
    return func_003FE6F0(ctx, key, value);
}
