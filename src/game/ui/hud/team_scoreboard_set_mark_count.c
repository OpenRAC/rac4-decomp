#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct TeamScoreboardState {
    u8 pad0[8];
    u8 flag;
    u8 pad9[3];
    s32 current;
    s32 target;
} TeamScoreboardState;

extern TeamScoreboardState team_scoreboard_state_short;

// Adopt arg0 as the target word and raise the flag when it changed.
void team_scoreboard_set_mark_count(s32 arg0) {
    if (team_scoreboard_state_short.target != arg0) {
        team_scoreboard_state_short.target = arg0;
        team_scoreboard_state_short.flag = 1;
    }
}
