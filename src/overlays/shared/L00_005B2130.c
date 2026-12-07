#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u128 D_0021F850[];
extern int D_00222EE0;
extern char D_00222250;

extern void func_L00_005B5D90(void *, s32, s64);

void func_L00_005B2130(u64 *arg0, s32 *arg1, s32 *arg2, s64 arg3, s32 arg4) {
    s64 *p;

    ((s32 *)D_00222EE0)[0] = 0x10000009;
    ((s32 *)D_00222EE0)[1] = 0;
    ((s32 *)D_00222EE0)[2] = 0;
    ((s32 *)D_00222EE0)[3] = 0x50000009;
    D_00222EE0 += 0x10;
    *(u128 *)D_00222EE0 = D_0021F850[0];
    D_00222EE0 += 0x10;
    p = (s64 *)D_00222EE0;
    if (arg4) {
        p[0] = 5;
    } else {
        p[0] = 0;
    }
    p[1] = arg3;
    p[2] = 0x154;
    p[3] = arg2[0];
    p[4] = arg1[0];
    p[5] = arg0[0];
    p[6] = arg2[1];
    p[7] = arg1[1];
    p[8] = arg0[1];
    p[9] = arg2[2];
    p[10] = arg1[2];
    p[11] = arg0[2];
    p[12] = arg2[3];
    p[13] = arg1[3];
    p[14] = arg0[3];
    p[15] = 0;
    D_00222EE0 += 0x80;
    func_L00_005B5D90(&D_00222250, 6, arg3);
}
