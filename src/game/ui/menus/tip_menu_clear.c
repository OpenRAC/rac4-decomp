#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 tip_menu_screens_short_view[];
#define D_30ECC0 (D_30ECC0_[0])

/* Zeroes the 0xA00 bytes of state of the four tip list screens. */
void tip_menu_clear(void) {
    fill_words(&tip_menu_screens_short, 0, 0xA00);
}
