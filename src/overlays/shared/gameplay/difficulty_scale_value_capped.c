#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

void difficulty_scale_value();                              /* extern */

/* Runs the difficulty factor routine with the difficulty level capped at the argument, then
   restores it. */
void difficulty_scale_value_capped(s32 max_difficulty) {
    s32 saved_difficulty;

    saved_difficulty = game_difficulty;
    if (max_difficulty < saved_difficulty) {
        game_difficulty = max_difficulty;
    }
    difficulty_scale_value();
    game_difficulty = saved_difficulty;
}
