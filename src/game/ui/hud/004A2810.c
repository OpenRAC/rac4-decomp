/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00497980(s32);
s32 func_0049B0D8(s32);
s32 func_0049F478();

/* Calls func_0049F478 and func_0049B0D8 on the screen, then plays sound 0xC. */
void func_004A2810(s32 screen) {
    func_0049F478();
    func_0049B0D8(screen);
    func_00497980(0xC);
}
