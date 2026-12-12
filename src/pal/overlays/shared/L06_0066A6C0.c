#include "common.h"
#include "pal/score_display.h"

extern Score D_L06_0038B480;
extern Pl *D_L06_00362AB8[];
extern u8 D_L06_0038BACC[];
extern void func_L06_00584338(s32);
extern void func_L06_00584318(s32, s32);
extern s32 func_00548108(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L06_0038B480;
}

static inline Pl **score_players(void)
{
    return D_L06_00362AB8;
}

static inline u8 *score_output(void)
{
    return D_L06_0038BACC;
}

static inline void score_set_time(s32 value)
{
    func_L06_00584338(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L06_00584318(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_00548108(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

void func_L06_0066A6C0(void)
{
#include "pal/score_display_body.inc"
}
