#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 av_options_states_short_view[];
#define D_30A490 (D_30A490_[0])

/* Clears the four 0x14-byte records of the second options page. */
void av_options_reset_states(void) {
    fill_words(&av_options_states_short, 0, 0x50);
}
