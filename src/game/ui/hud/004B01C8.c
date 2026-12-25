#include "common.h"
#include "names/game.h"

extern s8 D_3095B8[];
void team_scoreboard_draw(void);

// Run `team_scoreboard_draw`, then clear the byte at D_3095B8.
void func_004B01C8(void) {
    team_scoreboard_draw();
    D_3095B8[0] = 0;
}
