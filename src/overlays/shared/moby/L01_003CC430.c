/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L00_005F5268(s32, s32);
s32 func_L00_00675678(s32);
s32 func_L01_00591BD8(s32, s32, s32);

/* Calls two shared routines and then puts the moby in state 0xF. */
void func_L01_003CC430(s32 moby) {
    func_L00_00675678(1);
    func_L00_005F5268(0, 0);
    func_L01_00591BD8(moby, 0xF, -1);
}
