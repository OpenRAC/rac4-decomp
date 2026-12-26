/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
typedef struct {
    vu0_q velocity;
    f32 brake_rate;
    s32 start_color;
    s32 end_color;
    u8 f1C;
    u8 duration;
    u8 spin;
    u8 flags;
} BrakingPuffVars;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 f9;
    s16 life;
    f32 size;
    vu0_q position;
    BrakingPuffVars f20;
} BrakingPuffParticle;
f32 braking_puff_deceleration = 48.0f;
f32 braking_puff_rise_speed = 1.0f;
f32 braking_puff_flagged_start_factor = 3.0f;
f32 braking_puff_flagged_end_size = 1.0f;
f32 braking_puff_start_size_factor = 1.25f;
f32 braking_puff_end_size = 0.25f;
extern void math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(BrakingPuffParticle *);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ void set_length(vu0_q *v, f32 length) {
    *v = vu0_resize_at(v, length);
}

/* Moves a particle while its speed is braked to zero, raises it, blends its size and color over
   its life, fades the last 12 frames and frees it at the end of its life or outside 2 to 1021 on
   any axis. */
void particle_update_braking_puff(BrakingPuffParticle *particle) {
    BrakingPuffVars *vars = &particle->f20;
    f32 neg_speed;
    f32 life_fraction;
    f32 scale;
    s32 expired;
    vu0_q position;

    scale = 1.0f;
    particle->angle += vars->spin;
    particle->position = vu0_add_xyz(particle->position, vars->velocity);
    neg_speed = -length(vars->velocity);
    math_approach_accel(&vars->brake_rate, &neg_speed, 0.0f, 0.0f, braking_puff_deceleration * 0.00040000002f, neg_speed);
    set_length(&vars->velocity, -neg_speed);
    particle->position = vu0_add_z(particle->position, vu0_float_x(braking_puff_rise_speed * 0.020000001f));
    life_fraction = (f32)particle->life / (f32)vars->duration;
    if (vars->flags & 1) {
        f32 end = braking_puff_flagged_end_size;
        f32 start = braking_puff_flagged_start_factor * scale;
        particle->size = ((end - start) * life_fraction + start) * 210000.0f;
    } else {
        f32 end = braking_puff_end_size;
        f32 start = braking_puff_start_size_factor * scale;
        particle->size = ((end - start) * life_fraction + start) * 210000.0f;
    }
    particle->color = color_mix_pal(vars->end_color, vars->start_color, life_fraction);
    if (particle->life < 12) {
        particle->color = color_mix_pal(particle->color & 0xFFFFFF, particle->color, particle->life / 8.0f);
    }
    expired = 0;
    position = particle->position;
    if (vec_x(position) < 2.0f || vec_x(position) > 1021.0f || vec_y(position) < 2.0f || vec_y(position) > 1021.0f ||
        vec_z(position) < 2.0f || vec_z(position) > 1021.0f || timer_tick_short(&particle->life)) {
        expired = 1;
    }
    if ((u8)expired) {
        particle_free(particle);
    } else if (vars->brake_rate < 0.01f) {
        particle->life--;
    }
}
