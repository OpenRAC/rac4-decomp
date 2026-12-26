#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern s32 picture_gallery_menus_view[];
#define D_00320178 (D_00320178_[0])

/* Puts the player's 34-entry picture screen into state 1, which makes its update leave it, and
   plays a sound. */
void picture_gallery_menu_close(s32 player) {
    *(s32 *)((char *)&picture_gallery_menus + (player * 0x3AC)) = 1;
    ui_play_sound(0xC);
}
