#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern s64 map_selection_is_active(s32);

/* Calls `map_selection_is_active`, the test for an active target selection on a player's map. */
s64 map_selection_is_active_level(s32 player) {
    return map_selection_is_active(player);
}
