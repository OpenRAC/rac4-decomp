/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    s32 index;
    s32 f4;
    f32 f8;
    s16 fC;
    u8 fE;
} ToggleObjectVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    ToggleObjectVars *vars;
    u8 padB0[0xF4 - 0xB0];
    s32 fF4;
    f32 yaw;
} Moby;

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x40];
} Cuboid;

extern Cuboid *level_cuboids[1];
extern void moby_delete(Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern void moby_set_state(Moby *, s32, s32);

/* The distance on the ground plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The heading from one point to another. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}


/* The pitch from one point to another. */
static __inline__ f32 pitch(Moby *moby, Cuboid *c) {
    return math_atan2(distance_xy(moby->position, c->position), vu0_lane_z(c->position) - vu0_lane_z(moby->position));
}


/* Aims an object at its cuboid and starts it; an object without a cuboid is removed. */
void toggle_object_init_l05(Moby *moby) {
    ToggleObjectVars *vars = moby->vars;
    Cuboid *cuboid;

    if (vars->index == -1) {
        moby_delete(moby);
        return;
    }
    vars->fC = -1;
    vars->fE = 1;
    vars->f4 = 0;
    cuboid = &level_cuboids[0][vars->index];
    moby->fF4 = 0;
    moby->yaw = heading(moby->position, cuboid->position);
    vars->f8 = angle_sub(1.57079637f, pitch(moby, cuboid));
    moby_set_state(moby, 1, -1);
}
