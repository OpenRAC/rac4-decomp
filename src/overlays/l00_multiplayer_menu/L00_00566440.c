/* cflags: -fno-opt-stack -fno-schedule-insns */
#include "common.h"

extern s32 func_L00_00567B10(s32 arg0, s32 arg1);
extern s32 func_L00_00567E30(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 arg4);

// Sets option 0x1009 at level 0xFFFF to 1 on arg0, then calls func_L00_00567B10(arg0, 2).
void func_L00_00566440(s32 arg0) {
    s32 value[4];
    value[0] = 1;
    func_L00_00567E30(arg0, 0xFFFF, 0x1009, value, 4);
    func_L00_00567B10(arg0, 2);
}
