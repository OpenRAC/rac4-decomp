#include "common.h"

extern u8 D_3091A0[];

/* Starts fading out a player's counter HUD. */
void func_004AD868(s32 player) {
    *((s32 *)(D_3091A0 + (player * 0x50))) = 2;
}
