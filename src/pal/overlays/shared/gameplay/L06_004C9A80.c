#include "common.h"
#include "names/pal/level_06.h"

typedef struct {
    u8 _p0[0x70];
    s32 f70;
    s32 f74[5];
    u8 _p88[0x8C - 0x88];
    s16 f8C;
    s16 f8E;
} Vars_4C9A80;

typedef struct {
    u8 _p0[0xAC];
    Vars_4C9A80 *fAC;
} Moby_4C9A80;

Moby_4C9A80 *current_score_objective = 0;

extern void func_L00_006D7268(Moby_4C9A80 *);
extern void func_00474368(void *object, s32 state, s32 animation);

/* Records this moby as the current objective, turns the time limit in seconds into 60ths, fills
   missing per-difficulty goals with the base goal and enters state 1. */
void func_L06_004C9A80(Moby_4C9A80 *moby) {
    Vars_4C9A80 *vars;
    s32 *goal;
    s32 i;

    current_score_objective = moby;
    vars = *(Vars_4C9A80 **)((u8 *)moby + 0xAC);
    if (vars->f8C != -1) {
        vars->f8E = vars->f8C * 50.0f;
    }
    if (vars->f74[0] == 0) {
        goal = vars->f74;
        for (i = 4; i >= 0; i--) {
            *goal++ = vars->f70;
        }
    }
    func_L00_006D7268(moby);
    func_00474368(moby, 1, -1);
}
