/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L01_004C09C0();
s32 func_L01_00591BD8(s32, s32, s32);

/* Calls func_L01_004C09C0, then sets state 1. */
void func_L01_004C2760(s32 moby) {
    func_L01_004C09C0();
    func_L01_00591BD8(moby, 1, -1);
}
