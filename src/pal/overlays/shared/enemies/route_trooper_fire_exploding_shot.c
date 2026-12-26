/* cflags: @divpad -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x289];
    u8 f289;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_00223220[2];
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern vu0_q func_L01_004B53C8(Moby *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 difficulty_scale_value(f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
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

/* Fires a shot from the end of the barrel towards the target point, at most 10 degrees off the barrel's own direction. */
void route_trooper_fire_exploding_shot(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, muzzle, way;
    f32 yaw, pitch, aim_yaw, aim_pitch, turn, tilt, most, least;

    moby_joint_world_matrix_pal(moby, 6, frame);
    dir = frame[0];
    muzzle = vu0_add_xyz(vu0_scale_xyz(dir, vu0_const_x(0x3F666666)), frame[3]);
    way = vu0_sub_xyz(func_L01_004B53C8(moby), muzzle);
    yaw = math_atan2_pal(vec_x(dir), vec_y(dir));
    pitch = math_atan2_pal(length_xy(dir), vec_z(dir));
    aim_yaw = math_atan2_pal(vec_x(way), vec_y(way));
    aim_pitch = math_atan2_pal(length_xy(way), vec_z(way));
    most = 0.17453292f;
    least = -0.17453292f;
    turn = angle_sub_pal(aim_yaw, yaw);
    tilt = angle_sub_pal(aim_pitch, pitch);
    turn = most < turn ? most : turn;
    turn = least > turn ? least : turn;
    tilt = most < tilt ? most : tilt;
    tilt = least > tilt ? least : tilt;
    aim_yaw = angle_add_pal(yaw, turn);
    aim_pitch = angle_add_pal(pitch, tilt);
    way = vector_from_angles_pal(D_00223220, difficulty_scale_value(1.1f), aim_yaw, aim_pitch);
    exploding_shot_spawn(moby, muzzle, way, vars->f289);
}
