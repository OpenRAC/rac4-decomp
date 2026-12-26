#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 team_upgrade_screen_get(s32);
extern void gui_id_base_clear(s32);
extern u32 team_upgrade_open_player_mask;

/* Passes `team_upgrade_screen_get`(i) to `gui_id_base_clear` and clears bit i of `team_upgrade_open_player_mask`. */
void team_upgrade_close(s32 i) {
    gui_id_base_clear(team_upgrade_screen_get(i));
    team_upgrade_open_player_mask &= ~(1 << i);
}
