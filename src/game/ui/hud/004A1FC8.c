/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00157F98();
s32 func_0049B1A0(s32, s32);
s32 func_004A22D8(s32);
s32 func_004E0858();
s32 func_004E21D8(s32, s32, s32);

/* Runs a command through func_004E21D8, waits until func_00157F98 returns zero, clears the flag
   read by func_004A22E0 and switches to entry 0x21. */
void func_004A1FC8(void) {
    func_004E21D8(0xB, 0, 0);
    func_004E0858();
    do {

    } while (func_00157F98() != 0);
    func_004A22D8(0);
    func_0049B1A0(0, 0x21);
}
