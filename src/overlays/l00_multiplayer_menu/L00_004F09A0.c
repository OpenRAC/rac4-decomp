/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4BA0 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9150(s32, s32, s32, u32);

extern u32 func_L00_004F1738(u32);
extern u16 *D_00498C40;

/* Store the request word at dst in network order and return 2. */
s32 func_L00_004F09A0(u8 *dst) {
    DNAS_BEGIN(func_L00_004F09A0, 0, func_L00_004F9150);
    *(u16 *)dst = func_L00_004F1738(*D_00498C40);
    DNAS_END(func_L00_004F09A0, 0, func_L00_004F9150);
    return 2;
}
