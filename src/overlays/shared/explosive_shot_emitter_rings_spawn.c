/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q normal;
    u8 pad10[0x34];
    s32 f44;
} SparkVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    SparkVars *vars;
} SparkMoby;

extern s32 D_002239D0;
extern vu0_q quaternion_half_turn_between(void *, vu0_q, vu0_q, s32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u32 color_mix(u32, u32, f32);
extern s32 color_cycle_get(s32);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);
extern void ring_effect_spawn(vu0_q, vu0_q, s32, u32, f32, f32, f32, f32, f32, f32);

/* Sets turn to the given quaternion and quat to that of a turn by angle around a unit axis. */
static __inline__ void set_turns(vu0_q *turn, vu0_q first, vu0_q *quat, vu0_q axis, f32 angle) {
    *turn = first;
    *quat = vu0_axis_quat(axis, angle * 0.5f);
}

/* Spawns five rings that turn at random around the hit surface. */
void explosive_shot_emitter_rings_spawn(SparkMoby *spark) {
    SparkVars *vars = spark->vars;
    s32 i;

    for (i = 0; i < 5; i++) {
        f32 angle = rand_angle();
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
        position = vu0_add_xyz(vu0_scale_xyz(vu0_join(vu0_pair_floats(pair[0], pair[1]), zero), half), spark->position);
        life = rand_int(10, 10);
        tint = color_mix(0x20103080, 0x20208080, rand_range(0.0f, 1.0f));
        size = rand_range(0.5f, 0.5f);
        speed = rand_range(25.0f, 30.0f);
        spin = rand_range(3.0f, 3.0f);
        scale = rand_range(1.0f, 1.0f);
        grow = rand_range(0.95f, 1.05f);
        fade = rand_range(1.01f, 1.1f);
        if (vars->f44 == 2) {
            tint = color_cycle_get(0x20);
        }
        set_turns(&turn, quaternion_half_turn_between(&D_002239D0, vars->normal, vu0_join(zero, vu0_pair_const(0x3F800000, 0)), 1),
                  &quat, vars->normal, angle);
        quat_multiply(&velocity, &turn, &quat);
        ring_effect_spawn(position, velocity, life, tint, size, speed, spin, scale, grow, fade);
    }
}
