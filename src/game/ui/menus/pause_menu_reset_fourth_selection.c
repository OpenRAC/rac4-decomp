/* cflags: -O2 -G0 -Wuninitialized */
#include "common.h"
#include "pal/record_003099F0.h"
#include "names/game.h"
#include "names/game_data.h"
extern PalRecord003099F0 pause_menu_states[];

/* Resets the saved selection of a player's fourth pause menu page. */
void pause_menu_reset_fourth_selection(s32 player)
{
    pause_menu_states[player].unk0C = 0;
}
