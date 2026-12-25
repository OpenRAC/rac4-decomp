#include "score_display.h"
#include "names/game.h"

extern Score D_L10_0038B800;
extern Pl *D_L10_00362E38[];
extern u8 D_L10_0038BE4C[];
extern void func_L00_00658440(s32);
extern void func_L00_00658420(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L10_0038B800;
}

static inline Pl **score_players(void)
{
    return D_L10_00362E38;
}

static inline u8 *score_output(void)
{
    return D_L10_0038BE4C;
}

static inline void score_set_time(s32 value)
{
    func_L00_00658440(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00658420(row, value);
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
void func_L10_0067AC68(void)
{
#include "score_display_body.inc"
}
