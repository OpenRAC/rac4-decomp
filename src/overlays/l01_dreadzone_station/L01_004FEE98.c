/* cflags: @ee29 -O2 -G0 -Wuninitialized -mno-split-addresses */
#include "common.h"

extern u8 D_00223D80[];

/* Answers query 15 with the block at D_00223D80 (size 16); returns the block, or 0 for any other
   query. */
int func_L01_004FEE98(int a1, int query, u32 *size_out) {
    if (query != 15)
        return 0;
    *size_out = 16;
    return (u32)D_00223D80;
}
