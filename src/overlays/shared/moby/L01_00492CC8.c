#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xBE];
    u8 fBE;
};

void func_00591BD8(u8 *, s32, s32);


/* Clears bit 4 of the moby byte at +0xBE and puts the moby in state 2. */
void func_L01_00492CC8(Type1 *moby) {
    moby->fBE = (u8) (moby->fBE & 0xFB);
    func_00591BD8((u8 *)moby, 2, -1);
}
