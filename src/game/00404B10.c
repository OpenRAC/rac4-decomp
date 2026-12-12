/* cflags: @ee296 -O2 -G0 -fno-thread-jumps */
#include "common.h"

extern void func_00126E20(s32);
extern void func_00404BE8(s32, s32 *, s32 *, s32 *);
extern void func_00404CA0(s32, s32, s32, s32, s32, s32);
extern void func_004053C8(s32, s32, s32, s32, s32, s32);

void func_00404B10(s32 arg0, s32 arg1, s32 arg2, u32 arg3) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 s1;
    s32 odd;
    s32 v1;
    s32 half;

    s1 = arg1 ^ arg2;
    half = arg3 >> 1;
    odd = arg3 & 1;
    v1 = arg0 - 0x14;
    if (odd) {
        v1 = (arg0 - s1) - 0x14;
    }
    if (!odd) {
        *(s32 *)v1 = v1;
        func_00404BE8(half, &sp0, &sp4, &sp8);
        func_004053C8(arg0, arg0 + s1, arg0 - sp0, arg2, sp4, sp8);
    } else {
        *(s32 *)v1 = 0;
        func_00404BE8(half, &sp0, &sp4, &sp8);
        func_00404CA0(arg0 - s1, arg0, (arg0 - s1) - sp0, arg2, sp4, sp8);
    }
    func_00126E20(0);
    func_00126E20(2);
}
