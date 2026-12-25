/* cflags: @ee29 -O2 -G0 -Wuninitialized -mno-split-addresses */
#include "common.h"

extern u8 D_00223BE8[];

/* For callback kind 15, writes 16 through the size pointer and returns this class's table;
   returns 0 for any other kind. */
int func_L01_00457088(int a1, int kind, u32 *size) {
    if (kind != 15)
        return 0;
    *size = 16;
    return (u32)D_00223BE8;
}
