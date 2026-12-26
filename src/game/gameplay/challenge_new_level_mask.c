#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 new_level_mask;

/* Returns the mask of levels that the last progress refresh newly unlocked. */
s32 challenge_new_level_mask(void) {
    return new_level_mask;
}
