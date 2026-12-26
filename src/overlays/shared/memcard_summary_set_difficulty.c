#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_difficulty;
extern s32 memcard_summary_difficulty;

// Copies one global into another
void memcard_summary_set_difficulty(void) {
    memcard_summary_difficulty = game_difficulty;
}
