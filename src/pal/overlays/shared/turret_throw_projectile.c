/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} Type2;

typedef struct {
    u8 pad0[0x5F0];
    Type2 *weapon_moby;
} TurretVars;

typedef struct {
    u8 pad0[0xAC];
    TurretVars *fAC;
} Type3;

typedef void (*Hook)(Type3 *, vu0_q *, vu0_q *);

extern s32 D_00223220;
extern void moby_joint_world_position_pal(Type2 *, s32, vu0_q *);
extern vu0_q turret_get_aim_position(Type3 *);
extern f32 ballistic_launch_speed(vu0_q, vu0_q, void *, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern Hook *class_vtable_get_pal(s32, s32, s32);

static __inline__ void spawn(Type3 *self, vu0_q *muzzle, vu0_q *velocity) {
    Hook *hook = class_vtable_get_pal(0x99C, 0, 4);

    if (hook != NULL && *hook != NULL) {
        (*hook)(self, muzzle, velocity);
    }
}

/* Lobs an object from the muzzle towards the aim position, at most 30 degrees off the way the
   weapon moby faces, by calling the hook found for class 0x99C. */
void turret_throw_projectile(Type3 *moby) {
    TurretVars *pvars = moby->fAC;
    vu0_q muzzle;
    vu0_q velocity;
    f32 speed = 0.40000004f;
    f32 vertical_speed;
    f32 x;
    f32 turn;

    moby_joint_world_position_pal(pvars->weapon_moby, 1, &muzzle);
    vertical_speed = ballistic_launch_speed(muzzle, turret_get_aim_position(moby), NULL, speed, -0.0048f);
    x = vec_x(turret_get_aim_position(moby)) - vu0_lane_x(muzzle);
    turn = angle_sub_pal(math_atan2_pal(x, vec_y(turret_get_aim_position(moby)) - vu0_lane_y(muzzle)), pvars->weapon_moby->fF8);
    turn = turn < 0.5235988f ? turn : 0.5235988f;
    turn = turn > -0.5235988f ? turn : -0.5235988f;
    velocity = vector_level_from_angle(&D_00223220, speed, angle_add_pal(pvars->weapon_moby->fF8, turn));
    velocity = vu0_set_z(velocity, vu0_float_x(vertical_speed));
    spawn(moby, &muzzle, &velocity);
}
