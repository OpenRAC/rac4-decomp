#include "common.h"
#include "pal/score_display.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

extern Score score_state_block;
extern Pl *hero_list_l04[];
extern u8 score_ready_row_points[];
extern void team_scoreboard_set_mark_count_forward(s32);
extern void func_L00_006219E0(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &score_state_block;
}

static inline Pl **score_players(void)
{
    return hero_list_l04;
}

static inline u8 *score_output(void)
{
    return score_ready_row_points;
}

static inline void score_set_time(s32 value)
{
    team_scoreboard_set_mark_count_forward(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_006219E0(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void score_display_update_l04(void)
{
#include "pal/score_display_body.inc"
}
