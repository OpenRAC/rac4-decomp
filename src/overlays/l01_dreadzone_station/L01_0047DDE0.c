/* cflags: @ee29 -O2 -G0 -Wuninitialized -mno-split-addresses */
#include "common.h"

extern u8 D_00223C70[];

/* For selector 15, stores 16 in the size output and returns the table at D_00223C70, probably a
   class interface; otherwise returns 0. */
int func_L01_0047DDE0(int a1, int selector, u32 *size_out) {
    if (selector != 15)
        return 0;
    *size_out = 16;
    return (u32)D_00223C70;
}
