#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Clears bit arg0 in `team_scoreboard_state_short`; if no bits remain, sets its second word to 2, otherwise calls `ui_overlays_forget`(arg0, 0x40). */
extern void ui_overlays_forget(s32 arg0, s32 arg1);
extern s32 team_scoreboard_state_short[];

/* Removes a player from the team scoreboard's viewer mask; when none remain it sets state 2,
   otherwise it clears that player's overlay bit 0x40. */
void team_scoreboard_close(s32 player) {
    s32 viewers;

    viewers = team_scoreboard_state_short[0] & ~(1 << player);
    team_scoreboard_state_short[0] = viewers;
    if (viewers == 0) {
        team_scoreboard_state_short[1] = 2;
        return;
    }
    ui_overlays_forget(player, 0x40);
}
