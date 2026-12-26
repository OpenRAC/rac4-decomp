/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 drag;
    f32 size;
    f32 growth;
    s16 life;
} Vars;

typedef struct {
    u8 type, blend, texture, render;
    u32 color;
    u8 fade, kind;
    s16 life;
    u32 color2;
    vu0_q position;
    vu0_q previous;
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* Moves the particle and damps its step, grows it over its life and fades it out at the end. */
void particle_update_damped_grow_fade(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q step;
    f32 life, size;
    s32 alpha;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
        return;
    }
    step = vu0_sub_xyz(p->position, p->previous);
    step = vu0_set_w(step, vu0_w_bits(0));
    step = vu0_resize_at(&step, vars->drag);
    p->position = vu0_add_xyz(p->position, step);
    p->previous = vu0_add_xyz(p->previous, step);
    platform_carry_point(&p->position, &p->position, 0);
    platform_carry_point(&p->previous, &p->previous, 0);
    life = (f32)p->life;
    size = vars->size;
    size *= (vars->growth - 1.0f) * (life / (f32)vars->life) + 1.0f;
    p->position = vu0_set_w(p->position, vu0_w_float(size));
    if (p->life < p->fade) {
        alpha = (s32)(life / (f32)p->fade * 127.0f) << 24;
        p->color = alpha | (p->color & 0xFFFFFF);
        p->color2 = alpha | (p->color2 & 0xFFFFFF);
    }
}
