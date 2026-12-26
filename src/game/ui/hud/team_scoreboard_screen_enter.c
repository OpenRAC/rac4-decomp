#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    s32 fC;
    s32 f10;
} TeamScoreboardState;

extern void team_scoreboard_create(void);
extern void team_scoreboard_show_marks();
extern TeamScoreboardState team_scoreboard_state_short[];

/* Resets the `team_scoreboard_state_short` entry, then calls `team_scoreboard_show_marks` with its saved value if that is not negative. */
void team_scoreboard_screen_enter(void) {
    TeamScoreboardState *p;
    s32 one;

    team_scoreboard_create();
    one = 1;
    p = team_scoreboard_state_short;
    p->f4 = one;
    p->f8 = one;
    p->fC = -1;
    if (p->f10 >= 0) {
        p->fC = p->f10;
        team_scoreboard_show_marks(one, p->f10);
    }
}
