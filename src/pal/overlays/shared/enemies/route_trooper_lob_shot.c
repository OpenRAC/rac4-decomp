/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x28A];
    u8 f28A;
    u8 pad28B[0x4D8 - 0x28B];
    f32 f4D8;
    u8 pad4DC[0x558 - 0x4DC];
    f32 f558;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern s32 D_00223220;
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern vu0_q func_L01_004B53C8(Moby *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 difficulty_scale_value(f32);
extern f32 ballistic_launch_speed(vu0_q, vu0_q, void *, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void shot_spawn_along_direction(Moby *, vu0_q *, vu0_q *, s32, f32, f32);

/* Writes a new z into a vector. */
static __inline__ void put_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }

/* Shoots from the muzzle at the target's lead point, at most 20 degrees off the way the barrel points. */
void route_trooper_lob_shot(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q muzzle;
    vu0_q velocity;
    vu0_q target;
    vu0_q aim;
    f32 speed = 0.40000004f;
    f32 rise;
    f32 turn;
    f32 yaw;
    f32 way;

    moby_joint_world_position_pal(moby, 7, &muzzle);
    target = func_L01_004B53C8(moby);
    aim = vector_lerp(vu0_set_z(muzzle, vu0_float_x(vec_z(target))), target, 0.75f);
    rise = ballistic_launch_speed(muzzle, aim, NULL, difficulty_scale_value(speed), -0.0048f);
    way = math_atan2_pal(vec_x(aim) - vec_x(muzzle), vec_y(aim) - vec_y(muzzle));
    yaw = angle_add_pal(angle_add_pal(moby->yaw, vars->f4D8), vars->f558);
    turn = angle_sub_pal(way, yaw);
    turn = turn < 0.34906584f ? turn : 0.34906584f;
    turn = turn > -0.34906584f ? turn : -0.34906584f;
    way = angle_add_pal(yaw, turn);
    velocity = vector_level_from_angle(&D_00223220, difficulty_scale_value(speed), way);
    put_z(&velocity, rise);
    shot_spawn_along_direction(moby, &muzzle, &velocity, 0, 0.0048f, vars->f28A);
}
