#include "common.h"

extern s32 D_3092A0_[];
#define D_3092A0 (D_3092A0_[0])

/* Sets a player's d-pad panel to state 2, which fades it out and then removes it. */
void func_004AE280(s32 player) {
    *(s32 *)((u8 *)&D_3092A0 + (player * 0x64)) = 2;
}
