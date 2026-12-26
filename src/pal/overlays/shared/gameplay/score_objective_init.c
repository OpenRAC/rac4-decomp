#include "common.h"
#include "names/pal/level_06.h"
#include "names/pal/levels.h"

typedef struct {
    u8 _p0[0x70];
    s32 base_goal;
    s32 goals[5];
    u8 _p88[0x8C - 0x88];
    s16 time_limit_seconds;
    s16 time_left;
} ScoreObjectiveVars;

typedef struct {
    u8 _p0[0xAC];
    ScoreObjectiveVars *fAC;
} Moby_4C9A80;

Moby_4C9A80 *current_score_objective = 0;

extern void func_L00_006D7268(Moby_4C9A80 *);
extern void func_00474368(void *object, s32 state, s32 animation);

/* Records this moby as the current objective, turns the time limit in seconds into 60ths, fills
   missing per-difficulty goals with the base goal and enters state 1. */
void score_objective_init(Moby_4C9A80 *moby) {
    ScoreObjectiveVars *vars;
    s32 *goal;
    s32 i;

    current_score_objective = moby;
    vars = *(ScoreObjectiveVars **)((u8 *)moby + 0xAC);
    if (vars->time_limit_seconds != -1) {
        vars->time_left = vars->time_limit_seconds * 50.0f;
    }
    if (vars->goals[0] == 0) {
        goal = vars->goals;
        for (i = 4; i >= 0; i--) {
            *goal++ = vars->base_goal;
        }
    }
    func_L00_006D7268(moby);
    func_00474368(moby, 1, -1);
}
