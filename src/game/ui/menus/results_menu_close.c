#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern s32 results_menus_view[];
#define D_0031D100 (D_0031D100_[0])

/* Puts the player's results screen into state 1, which makes its update leave the screen, and
   plays a sound. */
void results_menu_close(s32 player) {
    *(s32 *)((char *)&results_menus + (player * 0x528)) = 1;
    ui_play_sound(0xC);
}
