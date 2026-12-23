/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4520 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern u8 D_00498AF4[];

/* Save 32 bytes from the incoming header for later requests. Return 32. */
s32 func_L00_004F0320(u8 *src) {
    u8 *dst;
    u32 i;

    DNAS_BEGIN(func_L00_004F0320, 0, func_L00_004F9150);
    dst = D_00498AF4;
    for (i = 0; i < 0x20; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L00_004F0320, 0, func_L00_004F9150);
    return 0x20;
}
