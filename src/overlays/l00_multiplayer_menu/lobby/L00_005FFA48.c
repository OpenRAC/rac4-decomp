/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_001638E8();
s32 disc_read_is_busy();

/* Calls func_001638E8 when a disc read is busy. */
void func_L00_005FFA48(void) {
    if (disc_read_is_busy() != 0) {
        func_001638E8();
    }
}
