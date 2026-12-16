/* Not matching yet: COMPILE: reads the hardware register 0x10002010 through a volatile hardcoded address (not allowed in matched C), and tools/ps2eeas_nops.py stops on the short bltz loop. (tools/check_func.py func_001469F8 nonmatching/core/func_001469F8.c --diff). Not part of the build. */
#include "common.h"

s32 func_001469F8(s32 mode)
{
    s32 r = 0;
    if (mode == 0) {
        while (*(volatile s32 *)0x10002010 < 0) {
        }
        r = 0;
    } else if (mode == 1) {
        r = *(volatile u32 *)0x10002010 >> 31;
    }
    return r;
}
