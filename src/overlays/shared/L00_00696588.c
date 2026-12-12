#include "common.h"

extern u8 D_1711A8[];

// Starts or resumes the operation if idle, ready, and offset 8 is clear.
s32 func_L00_00696588(s32 arg0) {
    if (D_1711A8[0x12] != 0) {
        return 0;
    }
    if (D_1711A8[0x10] == 0 || *(s32 *)(D_1711A8 + 8) != 0) {
        return 0;
    }
    D_1711A8[0x11] = 1;
    if (arg0 != 0) {
        D_1711A8[0x13] = 1;
    } else {
        D_1711A8[0x14] = 1;
    }
    return 1;
}
