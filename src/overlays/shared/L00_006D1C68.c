#include "common.h"

typedef struct {
    s16 f0;
    s16 f2;
} Type1;

extern s32 func_L00_005C88C0(s32);
extern Type1 D_004C4818[];
extern s32 D_171B40[];

// Computes XP thresholds and level counter from table and formulas up to D_171B40[2].
void func_L00_006D1C68(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 res;
    s32 max;
    s32 i;

    res = func_L00_005C88C0(arg0);
    *arg1 = 0;
    max = 0x5A;
    if (res != 0) {
        max = 0x3DE;
    }
    *arg2 = 0;
    *arg3 = 9;

    for (i = 0; i < max; i++) {
        if (i < 0x28) {
            *arg2 += D_004C4818[i].f0;
            *arg3 += D_004C4818[i].f2;
        } else {
            if (i < 0x5A) {
                s32 d1 = i - 0x28;
                s32 inc1;
                d1 = (d1 << 5) + (d1 << 3);
                inc1 = d1 + 0xBB8;
                *arg2 += inc1;
            } else {
                s32 d2 = i - 0x5A;
                s32 inc2;
                d2 = ((d2 << 6) + (d2 << 5)) + (d2 << 2);
                inc2 = d2 + 0x1388;
                *arg2 += inc2;
            }
            *arg3 += 1;
        }

        if (D_171B40[2] < *arg2) {
            return;
        }
        *arg1 = *arg2;
    }
    *arg3 += 1;
}
