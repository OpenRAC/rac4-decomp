/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 mission_banner_close();

/* Calls `mission_banner_close` and does nothing else. */
void mission_banner_release_for_player_mode(void) {
    mission_banner_close();
}
