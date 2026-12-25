#include "common.h"

void func_00497980(s32 a0);

extern s32 D_00320178_[];
#define D_00320178 (D_00320178_[0])

/* Puts the player's 34-entry picture screen into state 1, which makes its update leave it, and
   plays a sound. */
void func_004D8560(s32 player) {
    *(s32 *)((char *)&D_00320178 + (player * 0x3AC)) = 1;
    func_00497980(0xC);
}
