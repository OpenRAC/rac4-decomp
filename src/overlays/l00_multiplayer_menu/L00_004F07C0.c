/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4620 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern u8 D_00498C49;

/* Save the optional leading challenge byte from src and return 1. */
s32 func_L00_004F07C0(u8 *src) {
    DNAS_BEGIN(func_L00_004F07C0, 0, func_L00_004F9150);
    D_00498C49 = *src;
    DNAS_END(func_L00_004F07C0, 0, func_L00_004F9150);
    return 1;
}
