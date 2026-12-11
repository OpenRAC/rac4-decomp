#include "common.h"

extern void *func_00595D00(void *);
extern void *func_00595D70(void *);
extern void func_L00_005F6C28(void *, int, int);

// Validate state and flag requirements before advancing a record's level at +0x32.
s32 func_L01_005AC9D0(void *arg0, s32 arg1) {
    u8 *s0 = func_00595D00(arg0);

    if (s0 == 0) {
        return 0;
    }
    if (func_00595D70(arg0) == 0) {
        return 0;
    }
    if ((*(s32 *)s0 & 0x40) == 0) {
        return 0;
    }
    if (*(s32 *)(s0 + 4) & 0x80) {
        return 0;
    }
    if (arg1 <= s0[0x32]) {
        return 0;
    }
    if (arg1 < 5 && *(f32 *)(s0 + 0x104) <= 0.0f) {
        return 0;
    }
    if (arg1 == 4 && (*(s32 *)(s0 + 4) & 0xE000) == 0) {
        return 0;
    }
    if (arg1 == 3 && (*(s32 *)(s0 + 4) & 0x6000) == 0) {
        return 0;
    }
    if (arg1 == 2 && (*(s32 *)(s0 + 4) & 0x2000) == 0) {
        return 0;
    }
    if (s0[0x33] != 0) {
        func_L00_005F6C28(arg0, s0[0x33], 1);
    }
    s0[0x32] = arg1;
    *(s32 *)(s0 + 0xC) = 1;
    s0[0x35] = 0;
    return 1;
}
