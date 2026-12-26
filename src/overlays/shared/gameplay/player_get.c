#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 hero_by_player[];

/* Returns the entry for the player index in the per-player object array. */
s32 player_get(s32 player_index) {
    return hero_by_player[player_index];
}
