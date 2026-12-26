#include "pal/score_display.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

extern Score match_player_stats_l41;
extern Pl *hero_list_l41[];
extern u8 D_L41_0036DC4C[];
extern void hud_icon_feed_push_level(s32);
extern void hud_multiplier_set_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &match_player_stats_l41;
}

static inline Pl **score_players(void)
{
    return hero_list_l41;
}

static inline u8 *score_output(void)
{
    return D_L41_0036DC4C;
}

static inline void score_set_time(s32 value)
{
    hud_icon_feed_push_level(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    hud_multiplier_set_level(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

/* Updates the score display: the time left and the scores by team or by player, according to the
   game mode and options. */
void hud_score_display_update(void)
{
#include "pal/score_display_body.inc"
}
