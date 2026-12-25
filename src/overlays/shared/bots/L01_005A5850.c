/* cflags: -mno-split-addresses */
#include "common.h"

u8 *func_L01_005A5278(void);

/* Returns whether byte 2 of the structure from func_L01_005A5278 is nonzero. */
s32 func_L01_005A5850(void) {
    return func_L01_005A5278()[2] != 0;
}
