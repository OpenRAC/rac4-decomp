#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern u8 tip_menu_screens[];

/* Puts the tip list screen of one player into state 2, which makes its update leave the screen,
   and calls `ui_play_sound` with 0xC. */
void tip_menu_close(s32 player) {
    *((s32 *)(tip_menu_screens + (player * 0x280))) = 2;
    ui_play_sound(0xC);
}
