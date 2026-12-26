#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern u8 info_menus[];

/* Puts the player's description screen into state 1, which makes its update leave it, and plays
   a sound. */
void info_menu_close(s32 player) {
    *((s32 *)(info_menus + (player * 0x114))) = 1;
    ui_play_sound(0xC);
}
