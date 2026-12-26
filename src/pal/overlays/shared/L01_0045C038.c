/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q row[4];
} Matrix;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 shot_speed;
} TurretAttackWeights;

typedef struct {
    u8 pad0[0x5F0];
    u8 *f5F0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern TurretAttackWeights turret_attack_weights[];
extern s32 D_002239D0[2];

extern s32 turret_barrel_index_from_kind(u32);
extern s32 bot_target_is_in_vehicle(Moby *);
extern void moby_joint_world_matrix(u8 *, s32, vu0_q *);
extern f32 difficulty_scale_value_ntsc(f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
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

/* The pose of a turret's barrel: its matrix, its position and the shot's velocity towards the target,
 * held within the limits of the barrel's yaw and pitch unless the shot flies free. */
void func_L01_0045C038__pal(Moby *moby, s32 kind, vu0_q target, vu0_q *position, vu0_q *velocity, Matrix *pose, f32 yaw_limit,
                       f32 pitch_limit) {
    Matrix frame;
    Vars *vars = moby->vars;
    vu0_q dir;
    f32 yaw;
    f32 pitch;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 turn;
    f32 tilt;

    moby_joint_world_matrix(vars->f5F0, turret_barrel_index_from_kind(kind), frame.row);
    if (pose != NULL) {
        *pose = frame;
    }
    *position = frame.row[3];
    *velocity = vu0_sub_xyz(target, frame.row[3]);
    if (bot_target_is_in_vehicle(moby)) {
        *velocity = vu0_resize_at(velocity, difficulty_scale_value_ntsc(turret_attack_weights[kind].shot_speed * 0.020000001f));
    } else {
        dir = vu0_neg_xyz(frame.row[1]);
        yaw = math_atan2(vec_x(dir), vec_y(dir));
        pitch = math_atan2(length_xy(dir), vec_z(dir));
        aim_yaw = math_atan2(vec_x(*velocity), vec_y(*velocity));
        aim_pitch = math_atan2(length_xy(*velocity), vu0_lane_z(*velocity));
        turn = angle_sub(aim_yaw, yaw);
        turn = yaw_limit < turn ? yaw_limit : turn;
        turn = -yaw_limit > turn ? -yaw_limit : turn;
        tilt = angle_sub(aim_pitch, pitch);
        tilt = pitch_limit < tilt ? pitch_limit : tilt;
        tilt = -pitch_limit > tilt ? -pitch_limit : tilt;
        turn = angle_add(yaw, turn);
        tilt = angle_add(pitch, tilt);
        *velocity = vector_from_angles(D_002239D0, difficulty_scale_value_ntsc(turret_attack_weights[kind].shot_speed * 0.020000001f), turn, tilt);
    }
}
