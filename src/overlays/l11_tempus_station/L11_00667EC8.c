#include "score_display.h"
#include "names/game.h"

extern Score D_L11_0038B580;
extern Pl *D_L11_00362BB8[];
extern u8 D_L11_0038BBCC[];
extern void func_L00_00652E40(s32);
extern void func_L00_00637818(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

/* Returns the score block of the match. */
static inline Score *score_state(void)
{
    return &D_L11_0038B580;
}

/* Returns the table of players. */
static inline Pl **score_players(void)
{
    return D_L11_00362BB8;
}

/* Returns the output buffer of the score display. */
static inline u8 *score_output(void)
{
    return D_L11_0038BBCC;
}

/* Passes the time to the display. */
static inline void score_set_time(s32 value)
{
    func_L00_00652E40(value);
}

/* Passes the points of one row to the display. */
static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00637818(row, value);
}

/* Returns the score of a player slot. */
static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

/* Returns the team of a player. */
static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void func_L11_00667EC8(void)
{
#include "score_display_body.inc"
}
