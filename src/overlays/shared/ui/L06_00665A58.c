#include "score_display.h"
#include "names/game.h"

extern Score D_L06_0038B500;
extern Pl *D_L06_00362B38[];
extern u8 D_L06_0038BB4C[];
extern void func_L00_00654088(s32);
extern void func_L00_00652E40(s32, s32);
extern s32 match_get_player_score(s32);
extern s32 func_00512748(Pl *);

static inline Score *score_state(void)
{
    return &D_L06_0038B500;
}

static inline Pl **score_players(void)
{
    return D_L06_00362B38;
}

static inline u8 *score_output(void)
{
    return D_L06_0038BB4C;
}

static inline void score_set_time(s32 value)
{
    func_L00_00654088(value);
}

static inline void score_set_points(s32 row, s32 value)
{
    func_L00_00652E40(row, value);
}

static inline s32 score_lookup(s32 slot)
{
    return match_get_player_score(slot);
}

static inline s32 score_player_team(Pl *player)
{
    return func_00512748(player);
}

/* Sends the match's time left and the score of each row to the display: rows are summed from
   per-slot points or scores, or copied from a table, depending on the game mode. */
void func_L06_00665A58(void)
{
#include "score_display_body.inc"
}
