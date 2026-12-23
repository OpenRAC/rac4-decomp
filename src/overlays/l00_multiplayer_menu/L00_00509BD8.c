/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CDDD8 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 D_00499E48;

/* Return 1 when the device service is available or -8 otherwise. */
s32 func_L00_00509BD8(void) {
    s32 ret;

    DNAS_BEGIN(func_L00_00509BD8, 0, func_L00_005336A0);
    ret = -8;
    if (D_00499E48 == 1) {
        ret = 1;
    }
    DNAS_END(func_L00_00509BD8, 0, func_L00_005336A0);
    return ret;
}
