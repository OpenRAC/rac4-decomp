#include "score_display.h"
#include "names/game.h"

extern Score D_L02_0038B640;
extern Pl *D_L02_00362C78[];
extern u8 D_L02_0038BC8C[];
extern void func_L00_00658420(s32);
extern void func_L00_00654C20(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

/* Returns the score state block. */
static inline Score *score_state(void)
{
    return &D_L02_0038B640;
}

/* Returns the array of player pointers. */
static inline Pl **score_players(void)
{
    return D_L02_00362C78;
}

/* Returns the table of ready-made row scores. */
static inline u8 *score_output(void)
{
    return D_L02_0038BC8C;
}

/* Sends the remaining match time to the display; -1 means no limit. */
static inline void score_set_time(s32 value)
{
    func_L00_00658420(value);
}

/* Sends one row's score to the display. */
static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00654C20(row, value);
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
void func_L02_0066D3C8(void)
{
#include "score_display_body.inc"
}
