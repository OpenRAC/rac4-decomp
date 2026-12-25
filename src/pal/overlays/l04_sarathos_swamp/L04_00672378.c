#include "common.h"
#include "pal/score_display.h"
#include "names/pal/game.h"

extern Score D_L04_0038B5C0;
extern Pl *D_L04_00362BF8[];
extern u8 D_L04_0038BC0C[];
extern void func_L04_0058C158(s32);
extern void func_L04_0058C138(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L04_0038B5C0;
}

static inline Pl **score_players(void)
{
    return D_L04_00362BF8;
}

static inline u8 *score_output(void)
{
    return D_L04_0038BC0C;
}

static inline void score_set_time(s32 value)
{
    func_L04_0058C158(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L04_0058C138(row, value);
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
void func_L04_00672378(void)
{
#include "pal/score_display_body.inc"
}
