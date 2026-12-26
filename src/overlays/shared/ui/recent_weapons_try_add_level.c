#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void recent_weapons_try_add();                                  /* extern */

/* Forwards its arguments to `recent_weapons_try_add` and does nothing else. */
void recent_weapons_try_add_level(void) {
    recent_weapons_try_add();
}
