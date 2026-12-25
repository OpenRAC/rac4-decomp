/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L00_00568428(s32);
s32 func_L00_005684A0(s32, s32, s32);

/* Calls func_L00_00568428 with 0 and func_L00_005684A0, then returns 0. */
s32 func_L00_00566290(void) {
    func_L00_00568428(0);
    func_L00_005684A0(0, 0, 0);
    return 0;
}
