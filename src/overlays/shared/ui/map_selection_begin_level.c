#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void map_selection_begin();                                  /* extern */

/* Starts a target selection on a player's map by passing its arguments on to `map_selection_begin`. */
void map_selection_begin_level(void) {
    map_selection_begin();
}
