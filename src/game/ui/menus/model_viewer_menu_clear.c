#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 model_viewer_menus_short_view[];
#define D_322FC8 (D_322FC8_[0])

/* Zeroes the 0x168 bytes of state of the model viewer screen. */
void model_viewer_menu_clear(void) {
    fill_words(&model_viewer_menus_short, 0, 0x168);
}
