#include "score_display.h"
#include "names/game.h"
#include "names/level_11.h"
#include "names/levels.h"

extern Score score_state_block;
extern Pl *hero_list_l11[];
extern u8 score_ready_row_points[];
extern void team_scoreboard_set_mark_count_forward(s32);
extern void func_L00_0061E8A8(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

/* Returns the score block of the match. */
static inline Score *score_state(void)
{
    return &score_state_block;
}

/* Returns the table of players. */
static inline Pl **score_players(void)
{
    return hero_list_l11;
}

/* Returns the output buffer of the score display. */
static inline u8 *score_output(void)
{
    return score_ready_row_points;
}

/* Passes the time to the display. */
static inline void score_set_time(s32 value)
{
    team_scoreboard_set_mark_count_forward(value);
}

/* Passes the points of one row to the display. */
static inline void score_set_points(s32 row, s32 value)
{
    func_L00_0061E8A8(row, value);
}

/* Returns the score of a player slot. */
static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

/* Returns the team of a player. */
static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void score_display_update_l11(void)
{
#include "score_display_body.inc"
}
