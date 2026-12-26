#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void quick_select_clear_weapon_override();                                  /* extern */

/* Forwards its arguments to `quick_select_clear_weapon_override` and does nothing else. */
void quick_select_clear_weapon_override_level(void) {
    quick_select_clear_weapon_override();
}
