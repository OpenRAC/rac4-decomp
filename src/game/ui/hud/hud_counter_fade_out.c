#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 hud_counter_states_short[];

/* Starts fading out a player's counter HUD. */
void hud_counter_fade_out(s32 player) {
    *((s32 *)(hud_counter_states_short + (player * 0x50))) = 2;
}
