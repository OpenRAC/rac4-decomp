/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 team_upgrade_create_ui();

/* Enter callback of the team upgrade screens: creates their widgets with `team_upgrade_create_ui`. */
void team_upgrade_screen_enter(void) {
    team_upgrade_create_ui();
}
