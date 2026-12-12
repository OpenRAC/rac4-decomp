#include "common.h"
#include "pal/score_display.h"

extern Score D_L02_0038B640;
extern Pl *D_L02_00362C78[];
extern u8 D_L02_0038BC8C[];
extern void func_L02_0058C5B0(s32);
extern void func_L02_0058C590(s32, s32);
extern s32 func_00548108(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L02_0038B640;
}

static inline Pl **score_players(void)
{
    return D_L02_00362C78;
}

static inline u8 *score_output(void)
{
    return D_L02_0038BC8C;
}

static inline void score_set_time(s32 value)
{
    func_L02_0058C5B0(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L02_0058C590(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_00548108(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

void func_L02_006724B0(void)
{
#include "pal/score_display_body.inc"
}
