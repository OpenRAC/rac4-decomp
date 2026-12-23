/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D1B30 (src/levels/39_multiplayer_menu/L39_004D1B30.c, GPL-3.0), the same code in both games. */
#include "common.h"

extern s32 func_L00_00532910(void *, void *, s32 *, s32, void *, s32, s32, s32);

/* Decrypt blocks of eight bytes from input to output in context. Return
 * zero or an error on failure or short output. */
s32 func_L00_0055A058(void *context, void *input, void *output, s32 blocks) {
    s32 length;
    s32 status;

    while ((status = func_L00_00532910(context, output, &length, blocks * 8, input, blocks * 8, 0, 0)) == 0) {
        if (length != blocks * 8)
            status = -2;
        break;
    }
    return status;
}
