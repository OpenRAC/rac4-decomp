#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern s32 help_log_screens_view[];
#define D_00316D00 (D_00316D00_[0])

/* Puts the help log screen of one player into state 2, which makes its update leave the screen,
   and calls `ui_play_sound` with 0xC. */
void help_log_close(s32 player) {
    *(s32 *)((char *)&help_log_screens + (player * 0x9E0)) = 2;
    ui_play_sound(0xC);
}
