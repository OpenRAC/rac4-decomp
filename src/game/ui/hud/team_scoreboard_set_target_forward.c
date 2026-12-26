/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 team_scoreboard_set_mark_count();

/* Calls `team_scoreboard_set_mark_count` and does nothing else. */
void team_scoreboard_set_target_forward(void) {
    team_scoreboard_set_mark_count();
}
