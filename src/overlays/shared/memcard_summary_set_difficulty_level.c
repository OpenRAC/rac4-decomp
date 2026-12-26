#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

extern s32 memcard_summary_difficulty;

/* Copies the difficulty to `memcard_summary_difficulty`. */
void memcard_summary_set_difficulty_level(void) {
    memcard_summary_difficulty = game_difficulty;
}
