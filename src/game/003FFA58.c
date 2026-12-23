/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F7208 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_003FE928(void *, s32 *, void *, void *);
extern void func_00408598(u8 *);
extern s32 func_00408528(void *, s32, s32);
extern s32 func_003FE6F0(void *, void *, s32);
extern s32 D_003CCED8[];

/* Copies 8 bytes from a1 into a tracked buffer in pool a0, initialises them with func_00408598, checks them with func_00408528 and adds the buffer to the entry list under D_003CCED8.
 * Returns 0 or the first error code. */
s32 func_003FFA58(void *ctx, void *src) {
    s32 copy;
    s32 err;

    err = ((s32 (*)(void *, s32 *, void *, s32))func_003FE928)(ctx, &copy, src, 8);
    if (err != 0)
        return err;
    func_00408598((u8 *)copy);
    err = func_00408528(ctx, copy, 8);
    if (err != 0)
        return err;
    return func_003FE6F0(ctx, D_003CCED8, copy);
}
