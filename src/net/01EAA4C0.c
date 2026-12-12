/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA9550(s32 *, s64);
extern s32 func_01EAA7B8(s32, s32, void *);
extern void func_01EAB0B8(void);
extern u8 D_00168B84[];
extern s8 D_00168B85[];
extern s32 D_00168B88[];
extern s32 D_00168B8C[];
extern s32 D_00168B90[];
extern s32 D_00168B94[];
extern s32 D_00168B98[];
extern s32 D_1B23BC[];
extern s32 D_1B23C0[];
extern s32 D_1B23C4[];

s32 func_01EAA4C0(s32 arg0, u32 arg1, u32 arg2, s32 arg3) {
    s64 size;
    s32 r;

    if (D_00168B84[0] != 0) {
        return 0x3E8;
    }
    if (arg1 >= 0x101) {
        return 2;
    }
    if (arg2 >= 0x101) {
        return 2;
    }
    D_1B23BC[0] = arg1;
    D_1B23C0[0] = arg2;
    D_1B23C4[0] = arg0;
    D_00168B98[0] = arg3;
    r = func_01EA9550(D_00168B90, (s64)(u32)(arg2 * 4));
    if (r != 0) {
        return r;
    }
    size = (s64)(u32)(arg2 * arg1 * 4);
    r = func_01EA9550(D_00168B8C, size);
    if (r != 0) {
        return r;
    }
    r = func_01EA9550(D_00168B88, (s64)((u64)(u32)arg0 * 3));
    if (r != 0) {
        return r;
    }
    r = func_01EA9550(D_00168B94, size);
    if (r != 0) {
        return r;
    }
    D_00168B84[0] = 1;
    r = func_01EAA7B8(2, 0, func_01EAB0B8);
    if (r == 0) {
        D_00168B85[0] = 0;
    }
    return r;
}
