#include "common.h"

void func_00497980(s32 a0);

extern u8 D_00321650[];

/* Puts the player's 7-entry picture screen into state 1, which makes its update leave it, and
   plays a sound. */
void func_004D97A8(s32 player) {
    *((s32 *)(D_00321650 + (player * 0x124))) = 1;
    func_00497980(0xC);
}
