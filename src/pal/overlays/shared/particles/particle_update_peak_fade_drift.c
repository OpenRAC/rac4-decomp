/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    f32 alpha;
    f32 turn;
    f32 rate;
    vu0_q velocity;
} PeakFadeDriftVars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    PeakFadeDriftVars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Fades in to a peak and out again, slower near the end, while it grows, turns and moves; frees itself once invisible
 * or at its end. */
void particle_update_peak_fade_drift(Particle *p) {
    PeakFadeDriftVars *vars = &p->vars;

    if (vars->rate > 0.0f) {
        vars->alpha += vars->rate * 0.008400001f;
    } else if (vars->alpha > 0.03f) {
        vars->alpha += vars->rate * 0.008400001f;
    } else {
        vars->alpha += vars->rate * 0.008400001f * 0.2f;
        p->size += 6552.0005f;
    }
    if (vars->alpha <= 0.0244f || timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        if (vars->alpha >= 0.12f) {
            vars->rate = -vars->rate;
            vars->alpha += vars->rate * 0.008400001f;
        }
        p->size += 6552.0005f;
        p->color = (p->color & 0xFFFFFF) | ((s32)(vars->alpha * 255.0f) << 24);
        vars->turn += 0.0024f;
        if (vars->turn > 1.0f) {
            vars->turn -= 1.0f;
        }
        p->angle = (s32)(vars->turn * 255.0f);
        p->position = vu0_add_xyz(p->position, vars->velocity);
    }
}
