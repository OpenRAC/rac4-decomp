/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_005F5268(s32, s32);
s32 func_L00_00675678(s32);
s32 moby_set_state_level(s32, s32, s32);

/* Calls two shared routines and then puts the moby in state 0xF. */
void func_L01_003CC430(s32 moby) {
    func_L00_00675678(1);
    func_L00_005F5268(0, 0);
    moby_set_state_level(moby, 0xF, -1);
}
