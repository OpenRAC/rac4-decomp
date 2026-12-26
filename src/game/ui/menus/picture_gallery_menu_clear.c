#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 picture_gallery_menus_short_view[];
#define D_320178 (D_320178_[0])

/* Zeroes the 0xEB0 bytes of state of the four 34-entry picture screens. */
void picture_gallery_menu_clear(void) {
    fill_words(&picture_gallery_menus_short, 0, 0xEB0);
}
