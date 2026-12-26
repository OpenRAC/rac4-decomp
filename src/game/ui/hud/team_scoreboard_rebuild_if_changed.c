#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_00498D90(void);
extern void team_scoreboard_show_marks(void);
extern void team_scoreboard_create(void);
extern void team_scoreboard_release_ui(void);
typedef struct TeamScoreboardState { u8 pad0[8]; u8 flag; u8 pad9[3]; s32 current; s32 target; } TeamScoreboardState;
extern TeamScoreboardState team_scoreboard_state_short;

// When the current and target values of `team_scoreboard_state_short` differ, run the three
// transition calls, adopt the target and raise the flag; the flag is also
// raised when func_00498D90 returns nonzero.
void team_scoreboard_rebuild_if_changed(void) {
    if (team_scoreboard_state_short.current != team_scoreboard_state_short.target) {
        team_scoreboard_release_ui();
        team_scoreboard_create();
        team_scoreboard_state_short.current = team_scoreboard_state_short.target;
        team_scoreboard_show_marks();
        team_scoreboard_state_short.flag = 1;
    }
    if (func_00498D90() != 0) team_scoreboard_state_short.flag = 1;
}
