#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 ranked_scoreboard_redraw_pending[];
void ranked_scoreboard_draw_rows(void);

// Run `ranked_scoreboard_draw_rows`, then clear the byte at `ranked_scoreboard_redraw_pending`.
void ranked_scoreboard_redraw(void) {
    ranked_scoreboard_draw_rows();
    ranked_scoreboard_redraw_pending[0] = 0;
}
