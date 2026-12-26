/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x288];
    u8 f288;
    u8 pad289[0x310 - 0x289];
    vu0_q target_position;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_00223220;
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 difficulty_scale_value_capped(s32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void glow_shot_spawn(Moby *, vu0_q, vu0_q, f32);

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

/* Spawns a shot at the position of the moby's matrix, turned towards the target point. */
void hover_drone_fire_glow_shot(Moby *moby) {
    vu0_q frame[4];
    Vars *vars = moby->vars;
    vu0_q dir, step, turn;
    f32 yaw, pitch, yaw2, pitch2;

    moby_joint_world_matrix_pal(moby, 0, frame);
    dir = vu0_neg_xyz(frame[0]);
    step = vars->target_position;
    step = vu0_sub_xyz(step, frame[3]);
    yaw = math_atan2_pal(vec_x(dir), vec_y(dir));
    pitch = math_atan2_pal(length_xy(dir), vec_z(dir));
    yaw2 = math_atan2_pal(vu0_lane_x(step), vu0_lane_y(step));
    pitch2 = math_atan2_pal(length_xy(step), vu0_lane_z(step));
    yaw = angle_sub_pal(yaw2, yaw);
    pitch = angle_sub_pal(pitch2, pitch);
    turn = vector_from_angles_pal(&D_00223220, difficulty_scale_value_capped(3, 0.8000001f), yaw2, pitch2);
    glow_shot_spawn(moby, frame[3], turn, vars->f288);
}
