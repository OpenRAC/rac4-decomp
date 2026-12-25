/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00505D30(s32);

/* Calls func_00505D30 with 0xF; used by the tip list screen. */
void func_004CE3F0(void) {
    func_00505D30(0xF);
}
