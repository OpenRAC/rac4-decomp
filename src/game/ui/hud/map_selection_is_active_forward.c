/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s64 map_selection_is_active(s32);

/* Calls `map_selection_is_active` for the same player. */
s64 map_selection_is_active_forward(s32 player) {
    return map_selection_is_active(player);
}
