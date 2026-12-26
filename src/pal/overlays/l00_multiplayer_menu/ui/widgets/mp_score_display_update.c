#include "common.h"
#include "pal/l00_score_state.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern Pl *D_L00_00343E78[];
extern u8 D_L00_0036CD8C[];
extern void func_L00_0061E8A8(s32);
extern void ui_ranked_list_set_priority_forward_ntsc(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &mp_received_score_state.display;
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
    ui_ranked_list_set_priority_forward_ntsc(row, value);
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
void mp_score_display_update(void)
{
#include "pal/score_display_body.inc"
}
