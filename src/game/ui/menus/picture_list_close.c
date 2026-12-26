#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern s32 picture_list_screens[];

/* Puts the picture list screen of one player into state 2, which makes its update leave the
   screen, and calls `ui_play_sound` with 0xC. */
void picture_list_close(s32 player) {
    *(s32 *)((char *)picture_list_screens + (player * 0x15C)) = 2;
    ui_play_sound(0xC);
}
