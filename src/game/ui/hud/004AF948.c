#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_004AF740(s32);
extern void gui_id_base_clear(s32);
extern u32 team_upgrade_open_player_mask;

/* Passes func_004AF740(i) to `gui_id_base_clear` and clears bit i of `team_upgrade_open_player_mask`. */
void func_004AF948(s32 i) {
    gui_id_base_clear(func_004AF740(i));
    team_upgrade_open_player_mask &= ~(1 << i);
}
