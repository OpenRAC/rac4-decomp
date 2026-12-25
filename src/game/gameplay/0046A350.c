#include "common.h"
#include "names/game_data.h"

extern s32 new_level_mask;

/* Returns the mask of levels that the last progress refresh newly unlocked. */
s32 func_0046A350(void) {
    return new_level_mask;
}
