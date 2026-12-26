#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 item_select_screens_short_view[];
#define D_30EAA0 (D_30EAA0_[0])

/* Zeroes the 0x190 bytes of state of the four item select screens. */
void item_select_clear(void) {
    fill_words(&item_select_screens_short, 0, 0x190);
}
