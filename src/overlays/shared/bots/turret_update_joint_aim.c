/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x554];
    f32 f554;
    f32 f558;
    u8 pad55C[0x574 - 0x55C];
    f32 joint_pitch;
    f32 joint_yaw;
    u8 pad57C[0x5F0 - 0x57C];
    u8 *weapon_moby;
    u8 pad5F4[0x618 - 0x5F4];
    u8 f618;
} Vars;

typedef struct {
    u8 pad0[0x34];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
} Moby;

extern void moby_joint_world_matrix(u8 *, s32, vu0_q *);
extern s32 turret_joint_index_from_mode(u8);
extern vu0_q turret_get_aim_position(Moby *);
extern f32 math_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);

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

/* Turns the two joint angles of a turret towards the point it aims at, each within its limits. */
void turret_update_joint_aim(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir;
    vu0_q aim;
    f32 yaw;
    f32 pitch;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 sign;
    f32 turn;
    f32 tilt;

    moby_joint_world_matrix(vars->weapon_moby, turret_joint_index_from_mode(vars->f618), frame);
    dir = vu0_neg_xyz(frame[1]);
    yaw = math_atan2(vec_x(dir), vec_y(dir));
    pitch = math_atan2(length_xy(dir), vec_z(dir));
    aim = turret_get_aim_position(moby);
    aim = vu0_sub_xyz(aim, frame[3]);
    aim_yaw = math_atan2(vec_x(aim), vec_y(aim));
    aim_pitch = math_atan2(length_xy(aim), vec_z(aim));
    turn = angle_sub(aim_yaw, yaw);
    tilt = angle_sub(aim_pitch, pitch);
    sign = moby->mode_flags & 0x8000 ? -1.0f : 1.0f;
    vars->joint_yaw = angle_add(vars->f558, turn * sign);
    vars->joint_pitch = angle_add(vars->f554, -tilt);
    vars->joint_yaw = vars->joint_yaw < 1.2217305f ? vars->joint_yaw : 1.2217305f;
    vars->joint_yaw = vars->joint_yaw > -1.2217305f ? vars->joint_yaw : -1.2217305f;
    vars->joint_pitch = vars->joint_pitch < 1.0471976f ? vars->joint_pitch : 1.0471976f;
    vars->joint_pitch = vars->joint_pitch > -1.0471976f ? vars->joint_pitch : -1.0471976f;
}
