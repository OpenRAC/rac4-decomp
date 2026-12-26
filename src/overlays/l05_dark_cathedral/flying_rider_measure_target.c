/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    f32 yaw;
    f32 pitch;
} PathHeading;

typedef struct {
    u8 pad0[0xE0];
    vu0_q position;
    u8 padF0[0x4A0 - 0xF0];
    s32 f4A0;
} RiderTarget;

typedef struct {
    u8 pad0[0x460];
    f32 distance;
    f32 yaw;
    f32 pitch;
    u8 pad46C[4];
    RiderTarget *target;
    s32 target_f4A0;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern PathHeading *flying_rider_target_heading(Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);

static __inline__ f32 lane_x(vu0_q v) {
    f32 x;

    __asm__("qmfc2 %0, %1" : "=r"(x) : "j"(v));
    return x;
}

static __inline__ vu0_q length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q product = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz(product, vu0_ones()), saved, product);
}

static __inline__ vu0_q length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved);
}

/* Stores the distance, yaw and pitch from the object to its target, the two angles passed
   through `angle_sub` against the heading of the target's path. */
void flying_rider_measure_target(Moby *moby) {
    vu0_q delta;
    Vars *vars = moby->vars;
    PathHeading *path_heading;
    f32 y;

    vars->target_f4A0 = vars->target->f4A0;
    path_heading = flying_rider_target_heading(moby);
    delta = vu0_sub_xyz(moby->position, vars->target->position);
    vu0_store_x(&vars->distance, length_xyz(delta));
    y = vec_y(delta);
    vars->yaw = angle_sub(math_atan2(lane_x(delta), y), path_heading->yaw);
    vars->pitch = angle_sub(math_atan2(vu0_read_x(length_xy(delta)), vec_z(delta)), path_heading->pitch);
}
