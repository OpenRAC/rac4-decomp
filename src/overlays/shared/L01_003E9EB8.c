/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q normal;
    u8 pad10[0x34];
    s32 f44;
} SparkVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    SparkVars *fAC;
} Spark;

extern s32 D_002239D0;
extern vu0_q func_L01_00652B40(void *, vu0_q, vu0_q, s32);
extern f32 func_00472690(void);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern u32 func_00453C68(u32, u32, f32);
extern s32 func_0047ED10(s32);
extern void func_004534A0(vu0_q *, vu0_q *, vu0_q *);
extern void func_L01_00446848(vu0_q, vu0_q, s32, u32, f32, f32, f32, f32, f32, f32);

/* Sets turn to the given quaternion and quat to that of a turn by angle around a unit axis. */
static __inline__ void set_turns(vu0_q *turn, vu0_q first, vu0_q *quat, vu0_q axis, f32 angle) {
    *turn = first;
    *quat = vu0_axis_quat(axis, angle * 0.5f);
}

/* Throws five sparks in random directions around the hit surface. */
void func_L01_003E9EB8(Spark *spark) {
    SparkVars *vars = spark->fAC;
    s32 i;

    for (i = 0; i < 5; i++) {
        f32 angle = func_00472690();
        vu0_q zero = vu0_pair_const_q(0, 0);
        f32 pair[2];
        vu0_q position;
        vu0_q turn, quat, velocity;
        vu0_q half;
        s32 life;
        u32 tint;
        f32 size, speed, spin, scale, grow, fade;
        s32 vf15;

        half = vu0_const_x(0x3F000000);
        vu0_sin_cos(angle, pair, vf15);
        position = vu0_add_xyz(vu0_scale_xyz(vu0_join(vu0_pair_floats(pair[0], pair[1]), zero), half), spark->f10);
        life = func_00472590(10, 10);
        tint = func_00453C68(0x20103080, 0x20208080, func_004725D8(0.0f, 1.0f));
        size = func_004725D8(0.5f, 0.5f);
        speed = func_004725D8(25.0f, 30.0f);
        spin = func_004725D8(3.0f, 3.0f);
        scale = func_004725D8(1.0f, 1.0f);
        grow = func_004725D8(0.95f, 1.05f);
        fade = func_004725D8(1.01f, 1.1f);
        if (vars->f44 == 2) {
            tint = func_0047ED10(0x20);
        }
        set_turns(&turn, func_L01_00652B40(&D_002239D0, vars->normal, vu0_join(zero, vu0_pair_const(0x3F800000, 0)), 1),
                  &quat, vars->normal, angle);
        func_004534A0(&velocity, &turn, &quat);
        func_L01_00446848(position, velocity, life, tint, size, speed, spin, scale, grow, fade);
    }
}
