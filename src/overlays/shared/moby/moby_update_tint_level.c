#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void moby_update_tint();                                  /* extern */

/* Passes its arguments straight on to `moby_update_tint`. */
void moby_update_tint_level(void) {
    moby_update_tint();
}
