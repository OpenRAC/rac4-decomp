#include "score_display.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern Score mp_received_score_state;
extern Pl *hero_by_player_l00[];
extern u8 D_L00_0036CD8C[];
extern void func_L00_0061E8A8(s32);
extern void ui_ranked_list_set_priority_forward(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &mp_received_score_state;
}

static inline Pl **score_players(void)
{
    return hero_by_player_l00;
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
    ui_ranked_list_set_priority_forward(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Refreshes the on-screen match score display from the current scores and players. */
void mp_score_display_update(void)
{
#include "score_display_body.inc"
}
