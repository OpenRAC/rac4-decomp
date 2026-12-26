/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[4];
    s16 fade;
    u8 spin;
    u8 pad17[5];
    f32 phase;
} Vars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 game_frame_count;
extern vu0_q D_0022C880[];
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern f32 angle_add(f32, f32);
extern f32 math_sin(f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

/* Drifts with its velocity, which slows down and is pulled down by the weight in its w, and sways along the camera's
 * side; it fades out at the end of its life and is freed then. */
void particle_update_swaying_drift(Particle *particle) {
    Vars *vars = &particle->vars;

    platform_carry_point(&particle->position, &particle->position, 0);
    vars->velocity = vu0_scale_lit(vars->velocity, 0.9f);
    vars->velocity = vu0_sub_z(vars->velocity, vu0_float_x(vec_w(vars->velocity)));
    particle->position = vu0_add_xyz(particle->position, particle->vars.velocity);
    platform_carry_point(&particle->position, &particle->position, 0);
    if (game_frame_count % 10 == 0) {
        vars->phase = angle_add(vars->phase, 1.0f);
        add_to(&vars->velocity, vu0_resize_at(&D_0022C880[0], math_sin(vars->phase) * 0.0075f));
    }
    if (particle->life < vars->fade) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)((f32)particle->life / (f32)vars->fade * 128.0f) << 24);
    }
    particle->angle += vars->spin;
    if (timer_tick_short(&particle->life)) {
        particle_free(particle);
    }
}
