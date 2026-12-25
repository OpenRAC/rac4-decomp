/* cflags: -G0 */
#include "common.h"

extern s32 D_0022FEA4;
extern u8 D_003B4030[];

/* Stores the address of the table D_003B4030 in D_0022FEA4 and returns it. */
s32 func_L01_0052E778(void) {
    D_0022FEA4 = (s32)D_003B4030;
    return (u32)D_003B4030;
}
