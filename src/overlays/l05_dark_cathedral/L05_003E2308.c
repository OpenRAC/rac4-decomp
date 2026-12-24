/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 index;
    s32 f4;
    f32 f8;
    s16 fC;
    u8 fE;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xF4 - 0xB0];
    s32 fF4;
    f32 fF8;
} Moby;

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

extern Cuboid *D_00222BA0[1];
extern void func_0046BDD0(Moby *);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B58(f32, f32);
extern void func_00473A88(Moby *, s32, s32);

/* The distance on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The heading from one point to another. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return func_004539F0(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}


/* The pitch from one point to another. */
static __inline__ f32 pitch(Moby *moby, Cuboid *c) {
    return func_004539F0(distance_xy(moby->position, c->position), vu0_lane_z(c->position) - vu0_lane_z(moby->position));
}


/* Aims an object at its cuboid and starts it; an object without a cuboid is removed. */
void func_L05_003E2308(Moby *moby) {
    Vars *vars = moby->vars;
    Cuboid *cuboid;

    if (vars->index == -1) {
        func_0046BDD0(moby);
        return;
    }
    vars->fC = -1;
    vars->fE = 1;
    vars->f4 = 0;
    cuboid = &D_00222BA0[0][vars->index];
    moby->fF4 = 0;
    moby->fF8 = heading(moby->position, cuboid->position);
    vars->f8 = func_00453B58(1.57079637f, pitch(moby, cuboid));
    func_00473A88(moby, 1, -1);
}
