/* cflags: @ee29 -O2 -G0 -Wuninitialized -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

extern u8 turret_interface[];

/* Answers query 15 with the block at `turret_interface` (size 16); returns the block, or 0 for any other
   query. */
int func_L01_004FEE98(int a1, int query, u32 *size_out) {
    if (query != 15)
        return 0;
    *size_out = 16;
    return (u32)turret_interface;
}
