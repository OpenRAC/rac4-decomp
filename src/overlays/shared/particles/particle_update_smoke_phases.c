/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 color;
    s32 state;
    u8 spin;
    u8 pad9;
    u8 alpha;
    u8 duration;
    f32 rate;
    vu0_q velocity; /* w is the time of the fade */
} SmokeVars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    SmokeVars vars;
} SmokeParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(SmokeParticle *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* Updates a smoke particle: moves, spins and grows it and runs its alpha through fade-in,
   fade-out and hold states, freeing it when the last one ends. */
void particle_update_smoke_phases(SmokeParticle *particle) {
    SmokeVars *vars = &particle->vars;
    f32 w;

    particle->angle += vars->spin;
    particle->position = vu0_add_xyz(particle->position, vars->velocity);
    w = vec_w(particle->position);
    if (w != 0.0f) {
        if (w == 2.0f) {
            platform_carry_point(&particle->position, &particle->position, 0);
        }
        particle->position = vu0_set_w(particle->position, vu0_w_const(0x4000));
    }
    particle->size *= vu0_load_f(&vars->rate);
    if (vars->state == 0) {
        if (timer_tick_short(&particle->life)) {
            vars->state = 1;
            particle->life = 20;
            particle->color = vars->color | 0x7F000000;
        } else {
            particle->color = (((s32)((10 - particle->life) * 9.6f) + 32) << 24) | vars->color;
        }
    } else if (vars->state == 2) {
        if (timer_tick_short(&particle->life)) {
            particle_free(particle);
        } else {
            f32 ratio = (f32)particle->life / vars->duration;

            particle->color = ((s32)(vars->alpha * ratio + 0.0f) << 24) | (vars->color & 0xFFFFFF);
        }
    } else if (vars->state == 3) {
        timer_tick_short(&particle->life);
        {
            f32 ratio = (f32)(vars->duration - particle->life) / vu0_lane_w(vars->velocity);
            f32 capped = fmin_asm(ratio, 1.0f);

            /* FAKEMATCH: two empty statements on the capped ratio. local-alloc.c ranks the constants 1.0f and 0.0f (two
             * references each) by their lives alone, and the disc gives 1.0f the lower register: the 0.0f has to live two
             * insns longer, between the cap and the product. */
            __asm__("" : "=f"(capped) : "0"(capped));
            /* FAKEMATCH: the second of the two insns, see above. */
            __asm__("" : "=f"(capped) : "0"(capped));
            particle->color = ((s32)(vars->alpha * capped + 0.0f) << 24) | (vars->color & 0xFFFFFF);
        }
        if (vars->duration - particle->life >= (s32)vu0_lane_w(vars->velocity)) {
            vars->duration -= (s32)vu0_lane_w(vars->velocity);
            vars->state = 2;
        }
    } else {
        if (timer_tick_short(&particle->life)) {
            particle_free(particle);
        } else {
            particle->color = ((s32)(particle->life * 6.35f) << 24) | vars->color;
        }
    }
}
