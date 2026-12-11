#include "pal/score_display.h"

extern Score D_FB_003543B0;
extern Pl *D_FB_00336538[];
extern u8 D_FB_003549FC[];
extern void func_FB_004974F8(s32);
extern void func_FB_004974D8(s32, s32);
extern s32 func_FB_00547A08(s32);
extern s32 func_FB_00513120(Pl *);

static inline Score *score_state(void)
{
    return &D_FB_003543B0;
}

static inline Pl **score_players(void)
{
    return D_FB_00336538;
}

static inline u8 *score_output(void)
{
    return D_FB_003549FC;
}

static inline void score_set_time(s32 value)
{
    func_FB_004974F8(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_FB_004974D8(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_FB_00547A08(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_FB_00513120(player);
}

void func_FB_005484B8(void)
{
#include "pal/score_display_body.inc"
}
