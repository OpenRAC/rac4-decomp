#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void map_selection_has_choice();                                  /* extern */

/* Forwards its arguments to `map_selection_has_choice` and does nothing else. */
void map_selection_has_choice_level(void) {
    map_selection_has_choice();
}
