/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A370(u8 *a, u8 *b, s32 c);
extern s32 func_01EAAA90(u32 i, u32 j, s32 *out);
extern u8 D_00168B84[];
extern s32 D_00168B88[];
extern s32 D_00168B8C[];
extern s32 D_00168B90[];
extern s32 D_00168B94[];
extern s32 D_00168B98[];
extern u32 D_1B23BC[];
extern u32 D_1B23C0[];

// Walks the (index, count) byte pairs at arg3 and adds each to the table, calling the hooks; returns 0 when every pair is handled.
s32 func_01EAA898(s32 arg0, s32 arg1, s32 arg2, u8 *arg3, u32 arg4, s32 (*arg5)()) {
    s32 sp0;
    s32 sp4;
    s32 sp8;
    s32 spC;
    u32 s2;
    u8 *p;
    u8 b0;
    u8 b1;
    s32 *cnt;
    s32 *pd88;
    s32 n;

    if (D_00168B84[0] != 1) {
        return 5;
    }
    if (D_00168B8C[0] == 0) {
        return 5;
    }
    if (D_00168B90[0] == 0) {
        return 5;
    }
    if (D_00168B88[0] == 0) {
        return 5;
    }
    if (D_00168B94[0] == 0) {
        return 5;
    }
    if (arg3 == 0) {
        return 2;
    }
    if (arg4 < 2) {
        return 2;
    }
    sp4 = arg0;
    sp8 = arg1;
    spC = arg2;
    s2 = 0;
    while (s2 < arg4) {
        p = arg3 + s2;
        s2 += 2;
        b0 = p[0];
        b1 = p[1];
        if (b0 >= D_1B23C0[0] || b1 >= D_1B23BC[0]) {
            return 0x3E9;
        }
        if (func_01EAAA90(b0, b1, &sp0) != 0) {
            return 0x3E9;
        }
        if (sp0 == 0) {
            return 0x3E9;
        }
        cnt = (s32 *)D_00168B94[0];
        cnt[b0 * D_1B23BC[0] + b1] += 1;
        pd88 = D_00168B88;
        func_0011A370((u8 *)pd88[0], arg3 + s2, arg4 - s2);
        if (D_00168B98[0] != 0) {
            ((s32 (*)())D_00168B98[0])(b0, b1, sp4, sp8, spC, pd88[0]);
        }
        n = ((s32 (*)())sp0)(sp4, sp8, spC, pd88[0]);
        if (n < 0) {
            return 0x3E9;
        }
        s2 += n;
        if (arg4 < s2) {
            return 0x3E9;
        }
        if (arg5 != 0) {
            arg5(&sp4, &sp8, &spC);
        }
    }
    return 0;
}
