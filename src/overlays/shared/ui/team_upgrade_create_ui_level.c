#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void team_upgrade_create_ui();                                  /* extern */

/* Forwards its arguments to `team_upgrade_create_ui` and does nothing else. */
void team_upgrade_create_ui_level(void) {
    team_upgrade_create_ui();
}
