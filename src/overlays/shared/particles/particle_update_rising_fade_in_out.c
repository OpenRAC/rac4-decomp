/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 fading;
    u8 spin;
    f32 growth;
    f32 rise;
    u32 color;
} RisingFadeVars;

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
    RisingFadeVars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Spins, rises and grows; fades in over ten steps and then out over thirty, and frees itself. */
void particle_update_rising_fade_in_out(Particle *p) {
    RisingFadeVars *vars = &p->vars;

    p->angle += vars->spin;
    p->position = vu0_add_z(p->position, vu0_load_x(vars->rise));
    p->size *= vars->growth;
    if (vars->fading == 0) {
        if (timer_tick_short(&p->life)) {
            vars->fading = 1;
            p->life = 30;
            p->color = vars->color | 0x7F000000;
        } else {
            p->color = (((s32)((10 - p->life) * 9.6f) + 32) << 24) | vars->color;
        }
    } else {
        if (timer_tick_short(&p->life)) {
            particle_free(p);
            return;
        }
        p->color = ((s32)(p->life * 4.2333333f) << 24) | vars->color;
    }
}
