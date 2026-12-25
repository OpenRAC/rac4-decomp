#include "common.h"

extern s32 func_L00_00696490(s32, s32);
extern s32 func_L00_00696588(s32);
extern u8 D_1711A8[];

/* When the flag at D_1711A8+0x16 is set, passes the value at +0xC to func_L00_00696490, calls
   func_L00_00696588 with 0, then clears the flag and the byte at +0x11 and sets the value at
   +0xC to -1. */
void func_L00_00696438(void) {
    if (D_1711A8[0x16] != 0) {
        func_L00_00696490(*(s32 *)(D_1711A8 + 0xC), 0);
        func_L00_00696588(0);
        D_1711A8[0x16] = 0;
        *(s32 *)(D_1711A8 + 0xC) = -1;
        D_1711A8[0x11] = 0;
    }
}
