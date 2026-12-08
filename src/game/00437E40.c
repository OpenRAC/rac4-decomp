#include "common.h"

extern s32 D_0023AB20[];
s32 D_00221084 __attribute__((section(".sbss"))) = 0;
s32 D_00221088 __attribute__((section(".sbss"))) = 0;

/* On the first call, sets D_00221084 to D_0023AB20 + 0x900000; returns D_00221084. */
s32 func_00437E40(void) {
    if (D_00221088 == 0) {
        D_00221088 = 1;
        D_00221084 = D_0023AB20[0] + 0x900000;
    }
    return D_00221084;
}
