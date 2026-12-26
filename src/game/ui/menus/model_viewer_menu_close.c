#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32);
extern void menu_models_clear(void);

extern s32 model_viewer_menus_short_view[];
#define D_322FC8 (D_322FC8_[0])

/* Puts the player's model viewer screen into state 1, which makes its update leave it, plays a
   sound and clears the menu models. */
void model_viewer_menu_close(s32 player) {
    *(s32 *)((u8 *)&model_viewer_menus_short + (player * 0x168)) = 1;
    ui_play_sound(6);
    menu_models_clear();
}
