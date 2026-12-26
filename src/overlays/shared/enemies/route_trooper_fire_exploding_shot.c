/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x289];
    u8 f289;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_002239D0;
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 difficulty_scale_value(f32);
extern vu0_q func_L01_004B3898(Moby *);
extern f32 angle_add(f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void exploding_shot_spawn(Moby *, vu0_q, vu0_q, f32);

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root;
    vu0_q sum;

    sum = vu0_mul(v, v);
    sum = vu0_sum_xy(sum);
    root = vu0_sqrt(sum, saved);
    return vu0_read_x(root);
}

/* Spawns a shot in front of the moby, turned towards its target by at most ten degrees. */
void route_trooper_fire_exploding_shot(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, point, step;
    f32 yaw, pitch, aim_yaw, aim_pitch, turned, tilt, new_yaw, new_pitch;

    moby_joint_world_matrix(moby, 6, frame);
    dir = frame[0];
    point = vu0_add_xyz(vu0_scale_lit(dir, 0.9f), frame[3]);
    step = vu0_sub_xyz(func_L01_004B3898(moby), point);
    yaw = math_atan2(vec_x(dir), vec_y(dir));
    pitch = math_atan2(length_xy(dir), vec_z(dir));
    aim_yaw = math_atan2(vec_x(step), vec_y(step));
    aim_pitch = math_atan2(length_xy(step), vec_z(step));
    turned = angle_sub(aim_yaw, yaw);
    turned = turned > 0.17453292f ? 0.17453292f : turned;
    turned = turned < -0.17453292f ? -0.17453292f : turned;
    tilt = angle_sub(aim_pitch, pitch);
    tilt = tilt > 0.17453292f ? 0.17453292f : tilt;
    tilt = tilt < -0.17453292f ? -0.17453292f : tilt;
    new_yaw = angle_add(yaw, turned);
    new_pitch = angle_add(pitch, tilt);
    exploding_shot_spawn(moby, point, vector_from_angles(&D_002239D0, difficulty_scale_value(0.9166667f), new_yaw, new_pitch), vars->f289);
}
