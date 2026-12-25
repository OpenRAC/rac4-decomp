/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x370];
    u8 f370[6];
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

extern vu0_q D_L01_002225C0;
Type3 D_L01_002225D0 = { &D_L01_002225C0 };
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L01_0058BD08(Type2 *, s32, vu0_q *);
extern f32 func_00454328(f32, f32);

/* Adds up the turns that the running thrusters of an object give it; whether any is running. */
s32 func_L01_004ECEA8(Type2 *self, vu0_q *out) {
    Type1 *vars = self->fAC;
    Type4 moment;
    Type4 turn;
    s32 running = 0;
    s32 i;

    turn.q = 0;
    for (i = 0; i < 6; i++) {
        if (vars->f370[i] > 0x2D) {
            f32 force = func_00475FB0(-0.005f, 0.0f, (0x32 - vars->f370[i]) / 0x2D);
            vu0_q joint[4];
            vu0_q arm;
            vu0_q push;

            func_L01_0058BD08(self, i + 0xD, joint);
            arm = vu0_sub_xyz(joint[3], *D_L01_002225D0.f0);
            push = vu0_scale_xyz(joint[0], vu0_float_x(force));
            moment.q = vu0_cross_xyz(push, arm, push);
            turn.f[0] = func_00454328(turn.f[0], moment.f[0]);
            turn.f[1] = func_00454328(turn.f[1], moment.f[1]);
            running = 1;
        }
    }
    *out = turn.q;
    return running;
}
