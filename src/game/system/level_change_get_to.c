#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 level_change_to;

/* Returns the level being changed to. */
s32 level_change_get_to(void) {
    return level_change_to;
}
