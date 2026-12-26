/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/levels.h"

typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Limb;

typedef struct {
    u8 pad000[0xC8];
    s16 surface[4];
    u8 padD0[0x1E0 - 0xD0];
    vu0_q hip[4];
    u8 pad220[0x270 - 0x220];
    vu0_q foot[4];
    u8 foot_planted[4];
    u8 pad2B4[0x2C8 - 0x2B4];
    f32 angle[4];
    u8 pad2D8[0x300 - 0x2D8];
    Limb limbs[4];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

extern void walker_legs_swing_arm(Moby *, Vars *, s32);
extern s32 walker_leg_solve(Moby *, Vars *, s32, vu0_q *, vu0_q *);
extern s32 walker_foot_above_deep_surface(Vars *, s32, s32 *);

/* Turns a point by a moby's basis and adds its position. */
static __inline__ vu0_q step_point(const vu0_q *v, Moby *moby) { return vu0_turn_point(*v, moby->basis, moby->position); }

/* Updates the four legs: places each foot, solves the leg, marks a leg that could not reach,
   then turns its knee joint. */
void walker_legs_update(Moby *moby, Vars *vars) {
    s32 i;

    for (i = 0; i < 4; i++) {
        vu0_q place;
        vu0_q *foot;
        Limb *limb = &vars->limbs[i];

        walker_legs_swing_arm(moby, vars, i);
        foot = &vars->foot[i];
        place = step_point(foot - 9, moby);
        if (!(u8)walker_leg_solve(moby, vars, i, &place, foot)) {
            vars->foot_planted[i] = 0;
            if (!walker_foot_above_deep_surface(vars, i, 0)) {
                vars->surface[i] = -1;
            }
        }
        limb->turn = vu0_axis_quat_of(1, -vars->angle[i]);
    }
}
