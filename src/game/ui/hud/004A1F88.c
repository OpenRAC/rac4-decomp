/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_0049B0D8(s32);
s32 func_0049F478();
s32 func_004A1D88();
s32 func_005014B0(s32);

/* Calls func_0049F478 and func_0049B0D8, then closes the screen from func_004A1D88. */
void func_004A1F88(s32 screen) {
    func_0049F478();
    func_0049B0D8(screen);
    func_005014B0(func_004A1D88());
}
