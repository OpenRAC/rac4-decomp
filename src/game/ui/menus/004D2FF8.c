/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00505D30(s32);

/* Calls func_00505D30 with 0x11; used by the difficulty select screen. */
void func_004D2FF8(void) {
    func_00505D30(0x11);
}
