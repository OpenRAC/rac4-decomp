#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern u8 small_gallery_menus[];

/* Puts the player's 7-entry picture screen into state 1, which makes its update leave it, and
   plays a sound. */
void small_gallery_menu_close(s32 player) {
    *((s32 *)(small_gallery_menus + (player * 0x124))) = 1;
    ui_play_sound(0xC);
}
