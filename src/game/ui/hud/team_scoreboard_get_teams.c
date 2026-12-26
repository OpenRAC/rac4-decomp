#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_get(s32 index);
s32 team_scoreboard_empty_team = 0;

// Fetches records 0 and 1 from `ui_ranked_list_get` (falling back to `team_scoreboard_empty_team`) and swaps the two outputs when the order is wrong.
void team_scoreboard_get_teams(u8 **arg0, u8 **arg1) {
    u8 *tmp;

    *arg0 = (u8 *)ui_ranked_list_get(0);
    *arg1 = (u8 *)ui_ranked_list_get(1);
    if (*arg1 == 0) {
        *arg1 = (u8 *)&team_scoreboard_empty_team;
    }
    if (((*arg1)[4] != 0 && (*arg0)[4] == 0) ||
        ((*arg0)[4] != 0 && (*arg1)[4] != 0 && *(s32 *)*arg1 < *(s32 *)*arg0)) {
        tmp = *arg0;
        *arg0 = *arg1;
        *arg1 = tmp;
    }
}
