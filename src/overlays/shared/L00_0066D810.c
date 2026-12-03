#include "common.h"

extern u8 D_1D2200[];
s32 D_0021F5B8 = 0;
// Update the record at D_1D2200 from the arguments when the global flag is set.
void func_L00_0066D810(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u8 *p;
    u8 f;
    if (D_0021F5B8 == 0) {
        return;
    }
    p = D_1D2200;
    *(s32 *)(p + 0x2A8) = a0;
    if (p[0x40] != a1) {
        f = p[0x43];
        p[0x40] = a1;
        p[0x43] = f | 1;
    }
    if (*(s32 *)(p + 0x2AC) != a2) {
        f = p[0x43];
        *(s32 *)(p + 0x2AC) = a2;
        p[0x43] = f | 4;
    }
    if (p[0x41] != a3 || p[0x42] != a4) {
        f = p[0x43];
        p[0x42] = a4;
        p[0x41] = a3;
        p[0x43] = f | 2;
    }
}
