/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DCB20 (src/levels/39_multiplayer_menu/L39_004DB660.c, GPL-3.0), the same code in both games. */
#include "common.h"

/* Accept attribute 1 without storing it. Return zero for this selector
 * or an error. */
s32 func_L00_00518B10(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
