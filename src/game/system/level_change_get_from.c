#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 level_change_from;

/* Returns the level being changed from. */
s32 level_change_get_from(void) {
    return level_change_from;
}
