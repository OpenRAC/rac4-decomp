/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00159488(s32);
s32 func_00159528();

/* Stops the disc stream behind the movie file, waits for the drive and returns 1. */
s32 func_004F0A88(void) {
    func_00159528();
    func_00159488(0);
    return 1;
}
