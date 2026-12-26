#include "score_display.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"

extern Score D_L06_0038B500;
extern Pl *hero_list_l06[];
extern u8 D_L06_0038BB4C[];
extern void asset_load_start_next_level(s32);
extern void team_scoreboard_set_mark_count_forward(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L06_0038B500;
}

static inline Pl **score_players(void)
{
    return hero_list_l06;
}

static inline u8 *score_output(void)
{
    return D_L06_0038BB4C;
}

static inline void score_set_time(s32 value)
{
    asset_load_start_next_level(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    team_scoreboard_set_mark_count_forward(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void score_display_update_l06(void)
{
#include "score_display_body.inc"
}
