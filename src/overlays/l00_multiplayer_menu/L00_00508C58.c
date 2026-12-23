/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCE58 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 D_00499E48;
extern s32 func_L00_0050C908(void);
extern void func_L00_004F34F8(void);

/* Stop the device service and release its heap reference. Return zero or
 * -1. */
s32 func_L00_00508C58(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_L00_00508C58, 0, func_L00_005336A0);
    if (D_00499E48 == 1) {
        if (func_L00_0050C908() >= 0) {
            ret = 0;
            func_L00_004F34F8();
            D_00499E48 = 0;
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_L00_00508C58, 0, func_L00_005336A0);
    return ret;
}
