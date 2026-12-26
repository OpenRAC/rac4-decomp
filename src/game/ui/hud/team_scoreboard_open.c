#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 team_scoreboard_screen_get();
s32 gui_id_base_reset(s32);
s32 gui_context_select(s32);
s32 gui_context_current();
s32 gui_queue_screen(s32);
extern s32 team_scoreboard_state_short_view[];
#define D_3095B0 (D_3095B0_[0])

/* Adds a player to the team scoreboard's viewer mask, opening the overlay when the mask was
   empty. */
void team_scoreboard_open(s32 player) {
    s32 previous_context;

    if (team_scoreboard_state_short == 0) {
        previous_context = gui_context_current();
        gui_context_select(4);
        gui_id_base_reset(team_scoreboard_screen_get());
        gui_queue_screen(team_scoreboard_screen_get());
        gui_context_select(previous_context);
    }
    team_scoreboard_state_short |= 1 << player;
}
