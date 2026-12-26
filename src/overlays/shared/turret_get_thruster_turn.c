/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x278];
    u8 f278[6];
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type2;

typedef struct { vu0_q *f0; } Type3;

typedef union {
    vu0_q q;
    f32 f[4];
} Type4;

extern vu0_q turret_thruster_torque_center;
Type3 turret_thruster_torque_center_ptr = { &turret_thruster_torque_center };
extern f32 lerp_float(f32, f32, f32);
extern void moby_get_scaled_joint_matrix(Type2 *, s32, vu0_q *);
extern f32 angle_add(f32, f32);

/* Adds up the turns that the running thrusters of an object give it; whether any is running. */
s32 turret_get_thruster_turn(Type2 *self, vu0_q *out) {
    Type1 *vars = self->fAC;
    Type4 moment;
    Type4 turn;
    s32 running = 0;
    s32 i;

    turn.q = 0;
    for (i = 0; i < 6; i++) {
        if (vars->f278[i] > 0x70) {
            f32 force = lerp_float(-0.015f, 0.0f, (0x78 - vars->f278[i]) / 0x70);
            vu0_q joint[4];
            vu0_q arm;
            vu0_q push;

            moby_get_scaled_joint_matrix(self, i + 0xD, joint);
            arm = vu0_sub_xyz(joint[3], *turret_thruster_torque_center_ptr.f0);
            push = vu0_scale_xyz(joint[0], vu0_float_x(force));
            moment.q = vu0_cross_xyz(push, arm, push);
            turn.f[0] = angle_add(turn.f[0], moment.f[0]);
            turn.f[1] = angle_add(turn.f[1], moment.f[1]);
            running = 1;
        }
    }
    *out = turn.q;
    return running;
}
