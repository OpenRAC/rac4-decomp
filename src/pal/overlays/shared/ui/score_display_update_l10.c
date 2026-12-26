#include "pal/score_display.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

extern Score score_display_state;
extern Pl *hero_list_l10[];
extern u8 D_L10_0038BDCC[];
extern void ui_widgets_destroy_level(s32);
extern void ui_player_widgets_create_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &score_display_state;
}

static inline Pl **score_players(void)
{
    return hero_list_l10;
}

static inline u8 *score_output(void)
{
    return D_L10_0038BDCC;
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
    return func_00513820(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void score_display_update_l10(void)
{
#include "pal/score_display_body.inc"
}
