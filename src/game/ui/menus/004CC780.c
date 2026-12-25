/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00505D30(s32);

/* Calls func_00505D30 with 0xF; used by the item select screen. */
void func_004CC780(void) {
    func_00505D30(0xF);
}
