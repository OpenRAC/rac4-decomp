/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_004D31F0();
s32 func_005014A8(s32, s32);

/* Sets up the pause menu memory, then calls func_005014A8 with the argument and 1. */
void func_004D3338(s32 arg0) {
    func_004D31F0();
    func_005014A8(arg0, 1);
}
