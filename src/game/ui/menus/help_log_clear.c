#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 fill_words(void *, s32, s32);
extern s32 help_log_screens_short_view[];
#define D_316D00 (D_316D00_[0])

/* Zeroes the 0x2780 bytes of state of the four help log screens. */
void help_log_clear(void) {
    fill_words(&help_log_screens_short, 0, 0x2780);
}
