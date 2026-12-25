/* cflags: -mvu0-use-vf0-vf4 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct { vu0_q q; } Vector;
typedef struct Vars {
    char _p0[0x50];
    vu0_q f50;
} Vars;
typedef struct Moby {
    char _p0[0xAC];
    Vars *fAC;
} Moby;
typedef struct Trail {
    char _p0[0x10];
    vu0_q f10;
    vu0_q f20;
    char _p30[0x18];
    u8 f48;
    char _p49[7];
    vu0_q f50;
    vu0_q f60;
} Trail;

u32 D_002215F0 = 0x80805040;
extern u32 D_002215F4[];
extern s32 rand_below(s32);
extern void func_004932F0(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

/* A vector scaled. */
static __inline__ vu0_q scaled(const vu0_q *v, vu0_q scale) {
    return vu0_scale_xyz(*v, scale);
}


/* Places the two ends of a trail and their speeds, with a spark at each end when the trail is new, and adds the speed of its owner. */
void func_L01_0044B930(Moby *moby, Trail *trail, Vector start, Vector end, Vector startSpeed, Vector endSpeed) {
    Vars *vars = moby->fAC;

    trail->f10 = start.q;
    trail->f50 = end.q;
    if (trail->f48 == 0) {
        vu0_q none = vu0_zero_held();

        func_004932F0(&start.q, 2, 0.4f, 0.4f, D_002215F0, 0, rand_below(5), none, 0.0f, 0);
        func_004932F0(&end.q, 2, 0.4f, 0.4f, D_002215F4[0], 0, rand_below(5), none, 0.0f, 0);
    }
    trail->f20 = scaled(&startSpeed.q, vu0_const_x(0x3FA66666));
    trail->f20 = vu0_add_xyz(trail->f20, scaled(&vars->f50, vu0_const_x(0x40800000)));
    trail->f60 = scaled(&endSpeed.q, vu0_const_x(0x3FA00000));
    trail->f60 = vu0_add_xyz(trail->f60, scaled(&vars->f50, vu0_const_x(0xC0800000)));
}
