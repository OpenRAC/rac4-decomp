/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013AA20 (NTSC-U func_0013AA20, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* Converts a two-digit BCD byte to binary. */
u8 scf_bcd_to_bin(u8 bcd) {
    u32 tens = bcd >> 4;
    u8 correction = (u8)(tens * 6);
    return bcd - correction;
}
