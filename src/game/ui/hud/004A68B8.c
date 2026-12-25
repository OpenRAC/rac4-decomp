#include "common.h"

extern u8 D_308108[];

/* Sets a player's quick select state word to 1. */
void func_004A68B8(s32 player) {
    *((s32 *)(D_308108 + (player * 0xB8))) = 1;
}
