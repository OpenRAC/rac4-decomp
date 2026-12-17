#include "score_display.h"

extern Score D_L15_0038B600;
extern Pl *D_L15_00362C38[];
extern u8 D_L15_0038BC4C[];
extern void func_L00_006587F8(s32);
extern void func_L00_00658710(s32, s32);
extern s32 func_00546BC0(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L15_0038B600;
}

static inline Pl **score_players(void)
{
    return D_L15_00362C38;
}

static inline u8 *score_output(void)
{
    return D_L15_0038BC4C;
}

static inline void score_set_time(s32 value)
{
    func_L00_006587F8(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00658710(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_00546BC0(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

void func_L15_0068B5B8(void)
{
#include "score_display_body.inc"
}
