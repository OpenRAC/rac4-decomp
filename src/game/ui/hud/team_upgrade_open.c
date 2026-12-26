#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 team_upgrade_open_player_mask;

s32 team_upgrade_screen_get(s32);                             /* extern */
void gui_id_base_reset(s32);                               /* extern */
void gui_context_select(s32);                               /* extern */
s32 gui_context_current();                                /* extern */
void gui_queue_screen(s32);                               /* extern */
extern s32 team_upgrade_open_player_mask;

/* Marks a player's bit in `team_upgrade_open_player_mask` and opens that overlay's descriptor under the player's gui
   context. */
void team_upgrade_open(s32 player) {
    s32 previous_context;

    team_upgrade_open_player_mask = team_upgrade_open_player_mask | (1 << player);
    previous_context = gui_context_current();
    gui_context_select(player);
    gui_id_base_reset(team_upgrade_screen_get(player));
    gui_queue_screen(team_upgrade_screen_get(player));
    gui_context_select(previous_context);
}
