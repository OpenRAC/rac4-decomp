#include "common.h"
#include "pal/l00_score_state.h"
#include "names/pal/game.h"

extern Pl *D_L00_00343E78[];
extern u8 D_L00_0036CD8C[];
extern void func_L00_0061E8A8(s32);
extern void func_L00_0061E888(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L00_0036C740.display;
}

static inline Pl **score_players(void)
{
    return D_L00_00343E78;
}

static inline u8 *score_output(void)
{
    return D_L00_0036CD8C;
}

static inline void score_set_time(s32 value)
{
    func_L00_0061E8A8(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_0061E888(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Refresh the multiplayer score and remaining time. */
void func_L00_007027D8(void)
{
#include "pal/score_display_body.inc"
}
