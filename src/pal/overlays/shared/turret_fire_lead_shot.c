/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} TurretWeaponMoby;

typedef struct {
    u8 pad0[0x289];
    u8 f289;
    u8 pad28A[0x5F0 - 0x28A];
    TurretWeaponMoby *weapon_moby;
} TurretVars;

typedef struct {
    u8 pad0[0xAC];
    TurretVars *fAC;
} Type3;

extern s32 D_00223220;
extern void moby_joint_world_position_pal(TurretWeaponMoby *, s32, vu0_q *);
extern vu0_q turret_get_aim_position(Type3 *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 difficulty_scale_value(f32);
extern f32 ballistic_launch_speed(vu0_q, vu0_q, void *, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void shot_spawn_along_direction(TurretWeaponMoby *, vu0_q *, vu0_q *, s32, f32, f32);

/* Writes a new z into a vector. */
static __inline__ void put_z(vu0_q *v, f32 z) { *v = vu0_set_z(*v, vu0_float_x(z)); }
/* Shoots from the turret's muzzle at the target's lead point, at most 30 degrees off the way the turret faces. */
void turret_fire_lead_shot(Type3 *self) {
    TurretVars *vars = self->fAC;
    vu0_q muzzle;
    vu0_q velocity;
    vu0_q target;
    vu0_q aim;
    f32 speed = 0.40000004f;
    f32 rise;
    f32 turn;
    f32 yaw;

    moby_joint_world_position_pal(vars->weapon_moby, 1, &muzzle);
    target = turret_get_aim_position(self);
    aim = vector_lerp(vu0_set_z(muzzle, vu0_float_x(vec_z(target))), target, 0.75f);
    rise = ballistic_launch_speed(muzzle, aim, NULL, difficulty_scale_value(speed), -0.0048f);
    turn = angle_sub_pal(math_atan2_pal(vec_x(aim) - vec_x(muzzle), vec_y(aim) - vec_y(muzzle)), vars->weapon_moby->fF8);
    turn = turn < 0.5235988f ? turn : 0.5235988f;
    turn = turn > -0.5235988f ? turn : -0.5235988f;
    yaw = angle_add_pal(vars->weapon_moby->fF8, turn);
    velocity = vector_level_from_angle(&D_00223220, difficulty_scale_value(speed), yaw);
    put_z(&velocity, rise);
    shot_spawn_along_direction(vars->weapon_moby, &muzzle, &velocity, 0, 0.0048f, vars->f289);
}
