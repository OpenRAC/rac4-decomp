#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 ranked_scoreboard_state_short[];

/* Zeroes a 0x3C-byte block at `ranked_scoreboard_state_short` and then sets the flag word right after it to -1. */
void ranked_scoreboard_reset(void) {
    s32 *p = ranked_scoreboard_state_short;
    fill_words(p, 0, 0x3C);
    p[1] = -1;
}
