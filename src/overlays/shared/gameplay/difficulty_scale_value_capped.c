#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

extern f32 difficulty_scale_value(f32);

/* Runs the difficulty factor routine with the difficulty level capped at the argument, then
   restores it. */
f32 difficulty_scale_value_capped(s32 max_difficulty, f32 value) {
    s32 saved_difficulty;
    f32 scaled;

    saved_difficulty = game_difficulty;
    if (max_difficulty < saved_difficulty) {
        game_difficulty = max_difficulty;
    }
    scaled = difficulty_scale_value(value);
    game_difficulty = saved_difficulty;
    return scaled;
}
