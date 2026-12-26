#include "common.h"

typedef struct MobyView MobyView;
struct MobyView {
    char _p0[0xBE];
    u8 state_flags;
};

void func_00591BD8(u8 *, s32, s32);


/* Clears bit 4 of the moby byte at +0xBE and puts the moby in state 2. */
void func_L01_00492CC8(MobyView *moby) {
    moby->state_flags = (u8) (moby->state_flags & 0xFB);
    func_00591BD8((u8 *)moby, 2, -1);
}
