/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L00_005E60A0(s32);
s32 func_L01_00591BD8(s32, s32, s32);

/* Puts the bot into state 4 or 5 depending on func_L00_005E60A0(6); the two states each play one
   idle action. */
void func_L01_0045A280(s32 moby) {
    if (func_L00_005E60A0(6) == 0) {
        func_L01_00591BD8(moby, 4, -1);
        return;
    }
    func_L01_00591BD8(moby, 5, -1);
}
