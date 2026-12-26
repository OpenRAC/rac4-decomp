#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void team_scoreboard_set_mark_count();                                  /* extern */

/* Forwards its arguments to `team_scoreboard_set_mark_count` and does nothing else. */
void team_scoreboard_set_mark_count_forward(void) {
    team_scoreboard_set_mark_count();
}
