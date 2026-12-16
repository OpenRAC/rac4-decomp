#include "common.h"

extern s32 D_0030E9DC[];
extern s32 D_00171948[][8];
s32 D_0021FA2C = 0;
extern void func_004CA1D0(s32, s32);

void func_004CB0F0(s32 arg0)
{
    if (arg0 != 0) {
        D_0021FA2C = D_00171948[D_0030E9DC[0]][19];
        func_004CA1D0(2, 0);
    } else {
        func_004CA1D0(1, 0);
    }
}
