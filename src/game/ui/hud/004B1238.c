#include "common.h"
#include "names/game.h"

extern s8 D_309688[];
void ranked_scoreboard_draw_rows(void);

// Run `ranked_scoreboard_draw_rows`, then clear the byte at D_309688.
void func_004B1238(void) {
    ranked_scoreboard_draw_rows();
    D_309688[0] = 0;
}
