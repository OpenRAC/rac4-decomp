#include "common.h"

void func_00497980(s32 a0);

extern s32 D_30A490_[];
#define D_30A490 (D_30A490_[0])

/* Sets the player's second options page state to 2 (closing) and plays menu sound 12. */
void func_004B9BB0(s32 player) {
    *(s32 *)((unsigned char *)&D_30A490 + (player * 0x14)) = 2;
    func_00497980(0xC);
}
