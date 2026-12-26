#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void results_screen_reset_positions(void);
void results_screen_create(void);
extern s32 results_screen_state_short[];
// Call the two setup functions, then clear the word at `results_screen_state_short` and the word at +0x80.
void results_screen_enter(void) {
    results_screen_create();
    results_screen_reset_positions();
    results_screen_state_short[0] = 0;
    results_screen_state_short[32] = 0;
}
