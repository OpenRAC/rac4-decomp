#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern int results_screen_state_short[];

// Clear the bit at position arg0 from `results_screen_state_short`.
void results_screen_remove_viewer(s32 arg0) {
    s32 temp_v0;

    temp_v0 = results_screen_state_short[0x1] & ~(1 << arg0);
    results_screen_state_short[0x1] = temp_v0;
    if (temp_v0 == 0) {
        results_screen_state_short[0x1F] = 0x14;
        results_screen_state_short[0x0] = 0xF;
    }
}
