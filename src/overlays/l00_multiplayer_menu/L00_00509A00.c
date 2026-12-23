/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDC00 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 D_00499E48;

/* Return zero for the default device mode or -8 before initialization. */
s32 func_L00_00509A00(void) {
    s32 ret;

    DNAS_BEGIN(func_L00_00509A00, 0, func_L00_005336A0);
    ret = -8;
    if (D_00499E48 == 1) {
        ret = 0;
    }
    DNAS_END(func_L00_00509A00, 0, func_L00_005336A0);
    return ret;
}
