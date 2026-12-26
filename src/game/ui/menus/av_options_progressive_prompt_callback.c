#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32 arg0);
extern s8 progressive_switch_requested;
s8 display_mode_change_pending = 0;

/* Calls `ui_play_sound` with 0xE or 0xC, setting the two flags at `progressive_switch_requested` and `display_mode_change_pending` to match the branch. */
void av_options_progressive_prompt_callback(s32 arg0) {
    if (arg0 != 0) {
        progressive_switch_requested = 1;
        ui_play_sound(0xE);
        display_mode_change_pending = 1;
        return;
    }
    ui_play_sound(0xC);
    display_mode_change_pending = 0;
}
