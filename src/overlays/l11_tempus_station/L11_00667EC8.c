#include "score_display.h"

extern Score D_L11_0038B580;
extern Pl *D_L11_00362BB8[];
extern u8 D_L11_0038BBCC[];
extern void func_L00_00652E40(s32);
extern void func_L00_00637818(s32, s32);
extern s32 func_00546BC0(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L11_0038B580;
}

static inline Pl **score_players(void)
{
    return D_L11_00362BB8;
}

static inline u8 *score_output(void)
{
    return D_L11_0038BBCC;
}

static inline void score_set_time(s32 value)
{
    func_L00_00652E40(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00637818(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return func_00546BC0(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

void func_L11_00667EC8(void)
{
#include "score_display_body.inc"
}
