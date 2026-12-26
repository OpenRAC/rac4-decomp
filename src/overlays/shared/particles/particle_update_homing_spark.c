/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Target;

typedef struct {
    f32 endSize;
    f32 startSize;
    s16 totalLife;
    u8 spin;
    u8 startAlpha;
    f32 velocity[3];
    Target *target;
} Spark;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Spark sub;
} Particle;

extern s32 is_multiplayer;
extern u8 *local_hero;
f32 homing_spark_swirl_speed = 0.2f;
extern void platform_carry_point(vu0_q *dst, vu0_q *src, s32 flags);
extern vu0_q gravity_get_direction(u128 v, s32 flags);
extern s32 vector_xy_both_below(vu0_q v, f32 radius);
extern s32 timer_tick_short(s16 *timer);
extern void particle_free(Particle *particle);

typedef struct {
    u8 value;
} Flag;

/* A vector from three floats in memory. */
static __inline__ void set_step(vu0_q *out, const f32 *v) {
    vu0_q xy = vu0_load_pair(v[0], v[1]);

    *out = vu0_join(xy, vu0_load_pair(v[2], 0));
}

/* The length of a vector's first three lanes. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* A vector scaled to a length; resized_open stores the sum before the root is started. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

static __inline__ vu0_q resized_open(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* Whether the x and y of an offset are both within a range. */
static __inline__ Flag within_range(vu0_q offset, f32 range) {
    Flag flag;

    flag.value = fabs_asm(vec_x(offset)) <= range && fabs_asm(vec_y(offset)) <= range;
    return flag;
}

/* Updates a homing spark: it grows and fades in two stages, drifts, and swirls in toward its
   target when it is near. frame is read before it is set, as on the disc. */
void particle_update_homing_spark(Particle *particle) {
    Spark *vars = &particle->sub;
    s32 age;
    s32 alpha;
    s32 baseAlpha;
    s32 halfAlpha;
    f32 blend;
    vu0_q step;

    particle->roll += vars->spin;
    age = vars->totalLife - particle->life;
    if (age < 6) {
        blend = (f32)age / 5.0f;
        particle->size = vars->startSize + ((vars->endSize + vars->startSize) * 0.5f - vars->startSize) * blend;
        halfAlpha = vars->startAlpha >> 1;
        baseAlpha = vars->startAlpha;
        alpha = (s32)((f32)baseAlpha + (f32)(halfAlpha - baseAlpha) * blend);
    } else {
        blend = (f32)particle->life / (f32)(vars->totalLife - 6);
        particle->size = vars->endSize + ((vars->endSize + vars->startSize) * 0.5f - vars->endSize) * blend;
        alpha = (s32)((f32)(vars->startAlpha >> 1) * blend + 0.0f);
    }
    particle->color = (alpha << 24) | (particle->color & 0xFFFFFF);
    set_step(&step, vars->velocity);
    particle->position = vu0_add_xyz(particle->position, step);
    platform_carry_point(&particle->position, &particle->position, 0);
    if (vars->target != 0) {
        vu0_q offset = vu0_sub_xyz(vars->target->position, particle->position);

        if (within_range(offset, 2.0f).value) {
            vu0_q side;
            vu0_q push;
            u128 frame;

            if (is_multiplayer == 0) {
                side = vu0_cross_xyz(offset, *(vu0_q *)(local_hero + 0x270), offset);
            } else {
                side = vu0_cross_xyz(offset, gravity_get_direction(frame, 0), offset);
            }
            side = resized(side, homing_spark_swirl_speed);
            particle->position = vu0_add_xyz(particle->position, side);
            if (vector_xy_both_below(offset, 0.500001f)) {
                push = resized_open(offset, 0.03f);
            } else {
                push = vu0_resize_at(&offset, length_of(step));
            }
            push = vu0_add_z(push, vu0_const_x(0x3CA3D70A));
            vec_unpack(vars->velocity, push);
        }
    }
    if (timer_tick_short(&particle->life)) {
        particle_free(particle);
    }
}
