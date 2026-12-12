#include "common.h"

extern s32 func_15DB80(s32, s32);
extern s32 func_L00_00773230(s32, s32);
extern s32 D_002233A4;
extern s32 D_003B16D0[];

void func_L00_007731A0(s32 arg0, s32 arg1) {
    D_003B16D0[4] = arg0 + arg1;
    D_003B16D0[1] = arg0;
    D_002233A4 = func_L00_00773230(func_15DB80(0x90, arg0), arg1);
}
