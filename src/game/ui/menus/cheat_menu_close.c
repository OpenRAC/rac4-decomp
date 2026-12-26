#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern s32 cheat_menu_screens_view[];
#define D_0031A960 (D_0031A960_[0])

/* Puts the cheat menu of one player into state 2, which makes its update leave the screen, and
   calls `ui_play_sound` with 0xC. */
void cheat_menu_close(s32 player) {
    *(s32 *)((char *)&cheat_menu_screens + (player * 0x1A4)) = 2;
    ui_play_sound(0xC);
}
