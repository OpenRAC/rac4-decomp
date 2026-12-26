#include "score_display.h"
#include "names/game.h"
#include "names/level_14.h"
#include "names/levels.h"

extern Score score_state_block;
extern Pl *hero_list_l14[];
extern u8 score_ready_row_points[];
extern void ui_widgets_destroy_level(s32);
extern void ui_player_widgets_create_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &score_state_block;
}

static inline Pl **score_players(void)
{
    return hero_list_l14;
}

static inline u8 *score_output(void)
{
    return score_ready_row_points;
}

static inline void score_set_time(s32 value)
{
    ui_widgets_destroy_level(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    ui_player_widgets_create_level(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Sends the match time left to the HUD and then each team's or player's score, computed
   according to the game mode and options. */
void match_score_hud_update(void)
{
#include "score_display_body.inc"
}
