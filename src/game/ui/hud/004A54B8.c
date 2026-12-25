#include "common.h"
#include "names/game_data.h"

extern u8 hud_health[];

/* Starts fading out a player's health HUD. */
void func_004A54B8(s32 player) {
    u8 *hud;
    hud = hud_health + (player * 0x50);
    *(s32 *)(hud + 0x40) = 2;
}
