#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void map_selection_is_active();                                  /* extern */

/* Calls `map_selection_is_active`, the test for an active target selection on a player's map. */
void map_selection_is_active_level(void) {
    map_selection_is_active();
}
