#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void map_selection_cancel();                                  /* extern */

/* Forwards its arguments to `map_selection_cancel` and does nothing else. */
void map_selection_cancel_level(void) {
    map_selection_cancel();
}
