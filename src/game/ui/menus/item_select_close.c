#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

s32 item_select_release_models();
extern s32 item_select_screens_short_view[];
#define D_30EAA0 (D_30EAA0_[0])

/* Puts the item select screen of one player into state 2, calls `ui_play_sound` with 6 and
   `item_select_release_models`. */
void item_select_close(s32 player) {
    *((s32 *)((u32)&item_select_screens_short + (player * 0x64))) = 2;
    ui_play_sound(6);
    item_select_release_models();
}
