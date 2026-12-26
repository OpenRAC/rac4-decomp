#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 team_scoreboard_redraw_pending[];
void team_scoreboard_draw(void);

// Run `team_scoreboard_draw`, then clear the byte at `team_scoreboard_redraw_pending`.
void team_scoreboard_redraw(void) {
    team_scoreboard_draw();
    team_scoreboard_redraw_pending[0] = 0;
}
