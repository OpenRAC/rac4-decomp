#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void ui_play_sound(s32 a0);

extern s32 av_options_states_short_view[];
#define D_30A490 (D_30A490_[0])

/* Sets the player's second options page state to 2 (closing) and plays menu sound 12. */
void av_options_start_closing(s32 player) {
    *(s32 *)((unsigned char *)&av_options_states_short + (player * 0x14)) = 2;
    ui_play_sound(0xC);
}
