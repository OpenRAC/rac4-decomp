/* cflags: -G0 */
#include "common.h"

extern s32 D_0022FEA4;
extern u8 D_003B4130[];

/* Stores the address of the table D_003B4130 in D_0022FEA4 and returns it. */
s32 func_L01_0052EA10(void) {
    D_0022FEA4 = (s32)D_003B4130;
    return (u32)D_003B4130;
}
