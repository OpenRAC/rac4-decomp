#include "score_display.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

extern Score score_state_block;
extern Pl *hero_list_l02[];
extern u8 score_ready_row_points[];
extern void ui_player_widgets_create_level(s32);
extern void mission_banner_close_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

/* Returns the score state block. */
static inline Score *score_state(void)
{
    return &score_state_block;
}

/* Returns the array of player pointers. */
static inline Pl **score_players(void)
{
    return hero_list_l02;
}

/* Returns the table of ready-made row scores. */
static inline u8 *score_output(void)
{
    return score_ready_row_points;
}

/* Sends the remaining match time to the display; -1 means no limit. */
static inline void score_set_time(s32 value)
{
    ui_player_widgets_create_level(value);
}

/* Sends one row's score to the display. */
static inline void score_set_points(s32 row, s32 value)
{
    mission_banner_close_level(row, value);
}

/* Returns the match score of a player slot. */
static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

/* Returns the team row of a player. */
static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void score_display_update_l02(void)
{
#include "score_display_body.inc"
}
