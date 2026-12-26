#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 shop_menu_short_view[];
#define D_31B9B8 (D_31B9B8_[0])

/* Zeroes the 0x13B4 bytes of the shop screen state. */
void shop_menu_clear(void) {
    fill_words(&shop_menu_short, 0, 0x13B4);
}
