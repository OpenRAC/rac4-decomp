/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L01_0056E7F8();
s32 func_L01_00591BD8(s32, s32, s32);
s32 func_L01_005A8928(s32);

/* Runs two shared cleanup steps on the moby and switches it to state 9. */
void func_L01_004888A0(s32 moby) {
    func_L01_0056E7F8();
    func_L01_005A8928(moby);
    func_L01_00591BD8(moby, 9, -1);
}
