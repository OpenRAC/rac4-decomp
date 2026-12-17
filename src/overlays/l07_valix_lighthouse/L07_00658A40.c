#include "score_display.h"

extern Score D_L07_0038B480;
extern Pl *D_L07_00362AB8[];
extern u8 D_L07_0038BACC[];
extern void func_L00_00629EA0(s32);
extern void func_L00_006295A0(s32, s32);
extern s32 func_00546BC0(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L07_0038B480;
}

static inline Pl **score_players(void)
{
    return D_L07_00362AB8;
}

static inline u8 *score_output(void)
{
    return D_L07_0038BACC;
}

static inline void score_set_time(s32 value)
{
    func_L00_00629EA0(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_006295A0(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_00546BC0(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

void func_L07_00658A40(void)
{
#include "score_display_body.inc"
}
