#include "common.h"
#include "pal/score_display.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern Score D_L01_0038EAC0;
extern Pl *D_L01_003660F8[];
extern u8 mp_hud_player_scores[];
extern void func_L01_005DC338(s32);
extern void func_L01_005DC318(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L01_0038EAC0;
}

static inline Pl **score_players(void)
{
    return D_L01_003660F8;
}

static inline u8 *score_output(void)
{
    return mp_hud_player_scores;
}

static inline void score_set_time(s32 value)
{
    func_L01_005DC338(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L01_005DC318(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

/* Passes the match time left to the display, then a score for each team or player slot, taken
   from stored points or `match_get_player_score` depending on the game mode. */
void mp_hud_scores_update(void)
{
#include "pal/score_display_body.inc"
}
