/* cflags: -mno-split-addresses */
#include "common.h"

s32 *func_0011A1A0();

/* Stub that sets errno to 5 (I/O error) and returns -1. */
s32 func_00127260(void) {
    *func_0011A1A0() = 5;
    return -1;
}
