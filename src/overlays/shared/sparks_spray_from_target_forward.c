#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void sparks_spray_from_target();                                  /* extern */

/* Calls `sparks_spray_from_target`. */
void sparks_spray_from_target_forward(void) {
    sparks_spray_from_target();
}
