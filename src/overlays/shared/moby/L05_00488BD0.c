/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_L05_0057F4B0();
s32 func_L01_00591BD8(s32, s32, s32);
s32 func_L05_0055FAC8(s32);

/* Calls two routines on the object and then puts it in state 2. */
void func_L05_00488BD0(s32 moby) {
    func_L05_0057F4B0();
    func_L05_0055FAC8(moby);
    func_L01_00591BD8(moby, 2, -1);
}
