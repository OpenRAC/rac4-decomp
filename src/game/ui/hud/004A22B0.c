/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_0049B0D8(s32);
extern void func_0049F478(s32);

/* Calls func_0049F478 on the screen, then func_0049B0D8 with zero. */
void func_004A22B0(s32 screen) {
    func_0049F478(screen);
    func_0049B0D8(0);
}
