#include "common.h"

extern s32 D_002222D8;
s32 D_0021FFF0 = 0;
extern u16 D_110920[];
extern u8 D_110930[];
extern u16 D_116200[];
extern u8 D_116210[];
extern u16 D_117B40[];
extern u8 D_117B50[];
void func_L00_006790F8(void *, s32);

// Load the data set for a mode when it changes, and remember the previous mode.
void func_L00_00679CB8(s32 mode) {
    if (D_002222D8 == mode) {
        return;
    }
    switch (mode) {
    case 6:
        func_L00_006790F8(D_110930, D_110920[0]);
        break;
    case 10:
        func_L00_006790F8(D_116210, D_116200[0]);
        break;
    case 11:
        func_L00_006790F8(D_117B50, D_117B40[0]);
        break;
    default:
        return;
    }
    D_0021FFF0 = D_002222D8;
    D_002222D8 = mode;
}
