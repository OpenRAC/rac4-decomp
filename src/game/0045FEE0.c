#include "common.h"

/* PAL near-match donor: nonmatching/pal/game/func_00460720.c at 85133d8c. */
extern s32 D_0021DE10;
extern u8 D_000C2900[];
enum { limit = 0xC2500 };
extern s32 func_0011EF60(s32);
s32 D_0021EF14 = 0;

void func_0045FEE0(void) {
    s32 skip = 0;
    s32 test;
    if (D_0021DE10 == 0 || D_0021DE10 >= 40) {
        skip = 1;
    }
    if (skip != 0) {
        test = 1;
    } else {
        test = 0;
    }
    if (test == 0 && limit - 1 < (s32)D_000C2900) {
        D_0021EF14 = func_0011EF60(limit);
    }
}


extern void func_0011EFB0(s32 arg0);

/* Calls func_0011EFB0 if D_0021EF14 is non-zero, then zeros the global. */
void func_0045FF50(void) {
    if (D_0021EF14 != 0) {
        func_0011EFB0(D_0021EF14);
        D_0021EF14 = 0;
    }
}

