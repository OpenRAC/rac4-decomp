#include "score_display.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

extern Score score_display_state;
extern Pl *hero_list_l07[];
extern u8 D_L07_0038BACC[];
extern void ui_menu_enter_pending_page_forward(s32);
extern void ui_menu_enter_pending_page_level(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

/* Returns the score state block. */
static inline Score *score_state(void)
{
    return &score_display_state;
}

/* Returns the table of hero pointers. */
static inline Pl **score_players(void)
{
    return hero_list_l07;
}

/* Returns the byte array of scores used in the third scoring mode. */
static inline u8 *score_output(void)
{
    return D_L07_0038BACC;
}

/* Passes the time value to the display. */
static inline void score_set_time(s32 value)
{
    ui_menu_enter_pending_page_forward(value);
}

/* Sets the points shown in one row of the display. */
static inline void score_set_points(s32 row, s32 value)
{
    ui_menu_enter_pending_page_level(row, value);
}

/* Returns the score of a player slot. */
static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

/* Returns the team of a hero. */
static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Updates the score display: the time left, then the points of each row, per team or per player
   depending on the game mode. */
void score_display_update_l07(void)
{
#include "score_display_body.inc"
}
