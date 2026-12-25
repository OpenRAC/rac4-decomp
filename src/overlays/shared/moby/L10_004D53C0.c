/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L01_0056E7F8();
s32 func_L01_00591BD8(s32, s32, s32);
s32 func_L01_005A8928(s32);

/* Calls func_L01_0056E7F8, takes the moby's unit out of play with func_L01_005A8928 and puts the
   moby in state 1. */
void func_L10_004D53C0(s32 moby) {
    func_L01_0056E7F8();
    func_L01_005A8928(moby);
    func_L01_00591BD8(moby, 1, 0);
}
