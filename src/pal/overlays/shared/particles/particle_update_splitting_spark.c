/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 floor_z;
    f32 gravity;
    s32 texture;
} SplitVars;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    s32 f4;
    u8 f8;
    u8 pad9;
    s16 fA;
    f32 fC;
    vu0_q position;
    SplitVars motion;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern void func_00492AC8(vu0_q *, void *, s32, s32, s32, s32, u8, u8, s32, f32);
s32 spark_split_chance = 15;

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = 1;
    if (!(a < b))
        r = 0;
    return (u8)r;
}

/* Moves a falling particle; on the floor it splits into sparks and is removed. */
void particle_update_splitting_spark(Particle *particle) {
    SplitVars *vars = &particle->motion;
    vu0_q position_next;
    s32 life;
    f32 r;

    if (timer_tick_short(&particle->fA)) {
        vars->velocity = vu0_sub_z(vars->velocity, vu0_load_x(vars->gravity));
    }
    position_next = vu0_add_xyz(particle->position, vars->velocity);
    particle->f8 += 2;
    particle->position = position_next;
    if (below(vec_z(position_next), vars->floor_z)) {
        if (func_00472E40(spark_split_chance - 1) == 0) {
            f32 x, y, z;
            vu0_q *position;

            particle->position = vu0_set_z(particle->position, vu0_load_x(vars->floor_z));
            x = func_00472EB8(1.0f, 3.5f);
            position = &particle->position;
            y = func_00472EB8(1.0f, 3.5f);
            z = func_00472EB8(-1.0f, -1.5f);
            vars->velocity = vu0_mul_xyz(vars->velocity, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
            life = func_00472E70(50, 100);
            func_00492AC8(position, vars, particle->f4, vars->texture, life, 0, particle->f2, particle->f3, 0, particle->fC * 0.5f);
        } else {
            vu0_q *position;

            particle->position = vu0_set_z(particle->position, vu0_load_x(vars->floor_z));
            r = func_00472EB8(-5.0f, 5.0f) * 0.020000001f;
            position = &particle->position;
            vars->velocity = vu0_add_x(vars->velocity, vu0_float_x(r));
            r = func_00472EB8(-5.0f, 5.0f) * 0.020000001f;
            vars->velocity = vu0_add_y(vars->velocity, vu0_float_x(r));
            r = func_00472EB8(-0.5f, -1.0f);
            vars->velocity = vu0_scale_z(vars->velocity, vu0_float_x(r));
            life = func_00472E70(25, 50);
            func_00492AC8(position, vars, particle->f4, vars->texture, life, 0, particle->f2, particle->f3, 0, particle->fC * 0.25f);
        }
        particle_free(particle);
    }
}
