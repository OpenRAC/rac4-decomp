/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_001681B0[];
extern u32 D_00168B78;
extern u32 D_00168B7C;
extern u32 D_00168B80;
extern void func_01EA9A48(void);

// Draws the next word of the Mersenne Twister table and mixes it into a three-word state.
u32 func_01EA9BC8(void) {
    u32 y;
    u32 a;
    u32 b;

    if (++D_001681B0[625] >= 0x270) {
        func_01EA9A48();
    }
    y = D_00168B80 ^ D_001681B0[D_001681B0[625]];
    a = ((D_00168B78 << 25) | (D_00168B78 >> 7)) ^ y;
    b = ((y << 7) | (y >> 25)) ^ D_00168B7C;
    D_00168B78 = a;
    D_00168B7C = b;
    D_00168B80 = (a & y) | (b & ~y);
    return D_00168B80;
}
