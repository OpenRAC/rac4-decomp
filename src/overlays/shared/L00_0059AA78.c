#include "common.h"

extern u8 D_002366D0[][32][64];
extern s32 D_00222148;

// Zero byte 0x1D of each of the 32 rows of strip arg0, then mark slot arg0 of D_00222148 as -1.
void func_L00_0059AA78(s32 arg0) {
    s32 i;
    for (i = 0; i < 32; i++) {
        D_002366D0[arg0][i][0x1D] = 0;
    }
    (&D_00222148)[arg0] = -1;
}
