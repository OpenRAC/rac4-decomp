#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 info_menus_short_view[];
#define D_321140 (D_321140_[0])

/* Zeroes the 0x450 bytes of state of the four 6-entry description screens. */
void info_menu_clear(void) {
    fill_words(&info_menus_short, 0, 0x450);
}
