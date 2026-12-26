#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 challenge_menu_screens_short_view[];
#define D_30F820 (D_30F820_[0])

/* Zeroes the 0x40F0 bytes of state of the four level challenge screens. */
void level_challenge_menu_clear(void) {
    fill_words(&challenge_menu_screens_short, 0, 0x40F0);
}
