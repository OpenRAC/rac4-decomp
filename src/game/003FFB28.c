/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F72C8 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_003FE928(void *, s32 *, void *, void *);
extern s32 func_00408528(void *, s32, s32);

/* Copies the byte string a1 (pointer, length) into a tracked buffer in pool a0 and checks it with func_00408528. Returns 0 or the first error code. */
s32 func_003FFB28(void *ctx, s32 *bytes)
{
    s32 copy;
    s32 err;

    err = func_003FE928(ctx, &copy, (void *)bytes[0], (void *)bytes[1]);
    if (err == 0) {
        err = func_00408528(ctx, copy, bytes[1]);
    }
    return err;
}
