#include "pal/score_display.h"
#include "names/pal/game.h"

extern Score D_L41_0036D600;
extern Pl *D_L41_00344C38[];
extern u8 D_L41_0036DC4C[];
extern void func_L00_00621950(s32);
extern void func_L00_00621910(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L41_0036D600;
}

static inline Pl **score_players(void)
{
    return D_L41_00344C38;
}

static inline u8 *score_output(void)
{
    return D_L41_0036DC4C;
}

static inline void score_set_time(s32 value)
{
    func_L00_00621950(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00621910(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

/* Updates the score display: the time left and the scores by team or by player, according to the
   game mode and options. */
void func_L41_0062AC10(void)
{
#include "pal/score_display_body.inc"
}
