#include "common.h"
#include "pal/score_display.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

extern Score score_state_block;
extern Pl *hero_list_l02[];
extern u8 score_ready_row_points[];
extern void func_L02_0058C5B0(s32);
extern void cheat_menu_change_value_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &score_state_block;
}

static inline Pl **score_players(void)
{
    return hero_list_l02;
}

static inline u8 *score_output(void)
{
    return score_ready_row_points;
}

static inline void score_set_time(s32 value)
{
    func_L02_0058C5B0(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    cheat_menu_change_value_level(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

/* Sends the match time left to the HUD and then each team's or player's score, computed
   according to the game mode and options. */
void score_display_update_l02(void)
{
#include "pal/score_display_body.inc"
}
