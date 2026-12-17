#include "score_display.h"

extern Score D_L14_0038B6C0;
extern Pl *D_L14_00362CF8[];
extern u8 D_L14_0038BD0C[];
extern void func_L00_00658440(s32);
extern void func_L00_00658420(s32, s32);
extern s32 func_00546BC0(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L14_0038B6C0;
}

static inline Pl **score_players(void)
{
    return D_L14_00362CF8;
}

static inline u8 *score_output(void)
{
    return D_L14_0038BD0C;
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
    return func_00546BC0(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

void func_L14_0067B0E0(void)
{
#include "score_display_body.inc"
}
