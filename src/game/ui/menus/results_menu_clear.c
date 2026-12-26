#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 results_menus_short_view[];
#define D_31D100 (D_31D100_[0])

/* Zeroes the 0x14A0 bytes of state of the four results screens. */
void results_menu_clear(void) {
    fill_words(&results_menus_short, 0, 0x14A0);
}
