#include "pal/score_display.h"
#include "names/pal/game.h"

extern Score D_L10_0038B780;
extern Pl *D_L10_00362DB8[];
extern u8 D_L10_0038BDCC[];
extern void func_L00_00626408(s32);
extern void func_L00_006263E8(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L10_0038B780;
}

static inline Pl **score_players(void)
{
    return D_L10_00362DB8;
}

static inline u8 *score_output(void)
{
    return D_L10_0038BDCC;
}

static inline void score_set_time(s32 value)
{
    func_L00_00626408(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_006263E8(row, value);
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
void func_L10_0067FCD0(void)
{
#include "pal/score_display_body.inc"
}
