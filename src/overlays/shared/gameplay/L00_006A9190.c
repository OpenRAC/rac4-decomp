#include "common.h"
#include "names/level_00.h"

extern s32 hero_by_player[];

/* Returns the entry for the player index in the per-player object array. */
s32 func_L00_006A9190(s32 player_index) {
    return hero_by_player[player_index];
}
