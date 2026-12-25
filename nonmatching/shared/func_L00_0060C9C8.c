/* Not matching yet: BYTES 111/704 (66 words differ) (tools/try_func.py func_L00_0060C9C8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 color;
    s32 state;
    u8 spin;
    u8 pad9;
    u8 alpha;
    u8 duration;
    f32 rate;
    union {
        vu0_q q;
        f32 f[4];
    } velocity;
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

extern s32 func_00453508(s16 *);
extern void func_00490AC8(SmokeParticle *);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);

/* Updates a smoke particle: moves, spins and grows it and runs its alpha through fade-in,
   fade-out and hold states, freeing it when the last one ends. */
void func_L00_0060C9C8(SmokeParticle *particle) {
    SmokeVars *vars = &particle->vars;
    f32 w;

    particle->angle += vars->spin;
    particle->position = vu0_add_xyz(particle->position, vars->velocity.q);
    w = vec_w(particle->position);
    if (w != 0.0f) {
        if (w == 2.0f) {
            func_004EDD90(&particle->position, &particle->position, 0);
        }
        particle->position = vu0_set_w(particle->position, vu0_w_const(0x4000));
    }
    particle->size *= vars->rate;
    if (vars->state == 0) {
        if (func_00453508(&particle->life)) {
            vars->state = 1;
            particle->life = 20;
            particle->color = vars->color | 0x7F000000;
        } else {
            particle->color = (((s32)((10 - particle->life) * 9.6f) + 32) << 24) | vars->color;
        }
    } else if (vars->state == 2) {
        if (func_00453508(&particle->life)) {
            func_00490AC8(particle);
        } else {
            f32 ratio = (f32)particle->life / vars->duration;

            particle->color = ((s32)(vars->alpha * ratio + 0.0f) << 24) | (vars->color & 0xFFFFFF);
        }
    } else if (vars->state == 3) {
        func_00453508(&particle->life);
        particle->color = ((s32)(vars->alpha * fmin_asm((f32)(vars->duration - particle->life) / vars->velocity.f[3], 1.0f) + 0.0f) << 24) |
                          (vars->color & 0xFFFFFF);
        if (vars->duration - particle->life >= (s32)vars->velocity.f[3]) {
            vars->duration -= (s32)vars->velocity.f[3];
            vars->state = 2;
        }
    } else {
        if (func_00453508(&particle->life)) {
            func_00490AC8(particle);
        } else {
            particle->color = ((s32)(particle->life * 6.35f) << 24) | vars->color;
        }
    }
}
