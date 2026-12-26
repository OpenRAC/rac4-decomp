#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern u8 challenge_menu_screens[];

/* Puts the skill point list screen of one player into state 2, which makes its update leave
   the screen, and calls `ui_play_sound` with 0xC. */
void skill_point_menu_close(s32 player) {
    *((s32 *)(challenge_menu_screens + (player * 0x103C))) = 2;
    ui_play_sound(0xC);
}
