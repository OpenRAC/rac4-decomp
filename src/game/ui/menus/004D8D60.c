#include "common.h"

void func_00497980(s32 a0);

extern u8 D_00321140[];

/* Puts the player's description screen into state 1, which makes its update leave it, and plays
   a sound. */
void func_004D8D60(s32 player) {
    *((s32 *)(D_00321140 + (player * 0x114))) = 1;
    func_00497980(0xC);
}
