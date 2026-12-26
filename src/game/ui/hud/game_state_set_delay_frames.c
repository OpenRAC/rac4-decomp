#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 game_state_delay_frames;

/* Sets how many frames `game_state_apply_pending` waits before it applies the pending game state. */
void game_state_set_delay_frames(s32 value) {
    game_state_delay_frames = value;
}
