#include "pal/score_display.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

extern Score score_display_state;
extern Pl *hero_list_l07[];
extern u8 D_L07_0038BA4C[];
extern void ui_ranked_list_set_priority_forward(s32);
extern void func_L00_006219A0(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &score_display_state;
}

static inline Pl **score_players(void)
{
    return hero_list_l07;
}

static inline u8 *score_output(void)
{
    return D_L07_0038BA4C;
}

static inline void score_set_time(s32 value)
{
    ui_ranked_list_set_priority_forward(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_006219A0(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

/* Updates the score display: the time left, then the points of each row, per team or per player
   depending on the game mode. */
void score_display_update_l07(void)
{
#include "pal/score_display_body.inc"
}
