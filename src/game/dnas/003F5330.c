/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CFE20 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern s32 func_0012CB20(char *);

/* Return 1 if the IOP module search finds the device driver or zero. */
s32 func_003F5330(void) {
    s32 ret;

    DNAS_BEGIN(func_003F5330, 0, func_00404B10);
    ret = func_0012CB20(DNAS_STRING("Sys1_driver04")) >= 0;
    DNAS_END(func_003F5330, 0, func_00404B10);
    return ret;
}
