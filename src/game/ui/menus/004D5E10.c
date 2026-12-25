#include "common.h"

void func_00497980(s32 a0);

extern s32 D_0031D100_[];
#define D_0031D100 (D_0031D100_[0])

/* Puts the player's results screen into state 1, which makes its update leave the screen, and
   plays a sound. */
void func_004D5E10(s32 player) {
    *(s32 *)((char *)&D_0031D100 + (player * 0x528)) = 1;
    func_00497980(0xC);
}
