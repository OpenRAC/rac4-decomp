#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void cheat_menu_change_value();                                  /* extern */

/* Steps a cheat option through `cheat_menu_change_value`, passing its arguments along. */
void cheat_menu_change_value_level(void) {
    cheat_menu_change_value();
}
