#include "score_display.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

extern Score D_L05_0038BA00;
extern Pl *hero_list_l05[];
extern u8 D_L05_0038C04C[];
extern void ui_menu_enter_pending_page_level(s32);
extern void ui_widgets_destroy_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L05_0038BA00;
}

static inline Pl **score_players(void)
{
    return hero_list_l05;
}

static inline u8 *score_output(void)
{
    return D_L05_0038C04C;
}

static inline void score_set_time(s32 value)
{
    ui_menu_enter_pending_page_level(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    ui_widgets_destroy_level(row, value);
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
void score_display_update_l05(void)
{
#include "score_display_body.inc"
}
