/* Ported from func_L39_004BC120 in OpenRAC rac3-uya-decomp-pal (src/levels/39_multiplayer_menu/L39_004BC120.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
extern s32 (*D_0046687C[])(void);

s32 func_L00_004F7F20(void) {
    if (D_0046687C[0] != 0) {
        return D_0046687C[0]();
    }
    return 0;
}
