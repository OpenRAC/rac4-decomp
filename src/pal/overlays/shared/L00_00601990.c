#include "common.h"

s32 D_0021EC88 = 0;
s32 D_0021EC8C = 0;
extern s16 D_00206A1E[];

s32 func_00472E70(s32, s32);
void func_00489AE8(s32, s32, s32);
void func_L00_00601D20(s32, s32);

void func_L00_00601990(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;

    D_0021EC88 = arg0;
    D_0021EC8C = arg1 - arg0 + 1;
    n = func_00472E70(arg0, arg1) * 2;
    if (D_00206A1E[0] != 0) {
        func_L00_00601D20(n, -1);
    } else {
        func_00489AE8(n, 1, 0x400);
    }
}
