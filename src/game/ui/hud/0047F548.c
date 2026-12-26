#include "common.h"
#include "names/game_data.h"

extern s32 game_state_delay_frames;

/* Stores a value in `game_state_delay_frames`. */
void func_0047F548(s32 value) {
    game_state_delay_frames = value;
}
