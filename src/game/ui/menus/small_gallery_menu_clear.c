#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 small_gallery_menus_short_view[];
#define D_321650 (D_321650_[0])

/* Zeroes the 0x490 bytes of state of the four 7-entry picture screens. */
void small_gallery_menu_clear(void) {
    fill_words(&small_gallery_menus_short, 0, 0x490);
}
