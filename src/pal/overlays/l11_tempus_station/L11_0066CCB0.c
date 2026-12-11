#include "pal/score_display.h"

extern Score D_L11_0038B500;
extern Pl *D_L11_00362B38[];
extern u8 D_L11_0038BB4C[];
extern void func_L00_00621A00(s32);
extern void func_L00_006219E0(s32, s32);
extern s32 func_00548108(s32);
extern s32 func_00513820(Pl *);

static inline Score *score_state(void)
{
    return &D_L11_0038B500;
}

static inline Pl **score_players(void)
{
    return D_L11_00362B38;
}

static inline u8 *score_output(void)
{
    return D_L11_0038BB4C;
}

static inline void score_set_time(s32 value)
{
    func_L00_00621A00(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_006219E0(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_00548108(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00513820(player);
}

void func_L11_0066CCB0(void)
{
#include "pal/score_display_body.inc"
}
