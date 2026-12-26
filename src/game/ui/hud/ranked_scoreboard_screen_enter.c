#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void ranked_scoreboard_create(void);
extern void ranked_scoreboard_show_rows(void);
typedef struct RankedScoreboardState {
    int f0, f4, f8;
    char p[0x2C];
    unsigned char f38;
} RankedScoreboardState;
extern RankedScoreboardState ranked_scoreboard_state[];
/* Initialize the panel and start its positive selection. */
void ranked_scoreboard_screen_enter(void)
{
    ranked_scoreboard_create();
    ranked_scoreboard_state[0].f38 = ranked_scoreboard_state[0].f8 = 1;
    if (ranked_scoreboard_state[0].f4 > 0)
        ranked_scoreboard_show_rows();
}
