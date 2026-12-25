#include "common.h"
#include "names/core.h"

extern void *libc_memset(void *, s32, s32);
extern s8 D_00173A30[];
extern u8 D_0021E018[];

/* Clears the 0x188-byte record at D_00173A30 and sets its defaults: the two halfwords and the
   byte come from the arguments, several strings are emptied and two ids are set to -1. Always
   returns 1. */
s32 func_00161168(s16 value_17a, s16 value_17c, s32 value_23) {
    libc_memset(D_00173A30, 0, 0x188);
    D_00173A30[0x23] = value_23;
    *(s16 *)(D_00173A30 + 0x17A) = value_17a;
    *(s16 *)(D_00173A30 + 0x17C) = value_17c;
    D_00173A30[0x1] = D_0021E018[0];
    D_00173A30[0x12] = 0;
    D_00173A30[0x13] = 0;
    D_00173A30[0x14] = 0;
    D_00173A30[0x15] = 0;
    D_00173A30[0x16] = 0;
    D_00173A30[0x20] = 0;
    D_00173A30[0x21] = 0;
    *(s32 *)(D_00173A30 + 0x18) = 0;
    *(s32 *)(D_00173A30 + 0x1C) = 0;
    D_00173A30[0x24] = 0;
    D_00173A30[0x44] = 0;
    D_00173A30[0x64] = 0;
    D_00173A30[0x84] = 0;
    *(s32 *)(D_00173A30 + 0xA4) = -1;
    D_00173A30[0xA8] = 0;
    *(s32 *)(D_00173A30 + 0xBC) = -1;
    *(s32 *)(D_00173A30 + 0xC4) = 0;
    D_00173A30[0x168] = 0;
    *(s16 *)(D_00173A30 + 0x17E) = 0;
    *(s16 *)(D_00173A30 + 0x180) = 0;
    return 1;
}
