/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_001681B0[];
extern u32 D_00168BF8;
extern u32 D_00168BFC;
extern u32 D_00168C00;
extern void func_01EA9A48(void);

// Draws the next word of the Mersenne Twister table and mixes it into a three-word state.
u32 func_01EA9BC8__pal(void) {
    u32 y;
    u32 a;
    u32 b;

    if (++D_001681B0[625] >= 0x270) {
        func_01EA9A48();
    }
    y = D_00168C00 ^ D_001681B0[D_001681B0[625]];
    a = ((D_00168BF8 << 25) | (D_00168BF8 >> 7)) ^ y;
    b = ((y << 7) | (y >> 25)) ^ D_00168BFC;
    D_00168BF8 = a;
    D_00168BFC = b;
    D_00168C00 = (a & y) | (b & ~y);
    return D_00168C00;
}
