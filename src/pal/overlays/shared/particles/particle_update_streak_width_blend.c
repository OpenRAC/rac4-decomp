/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    f32 speed;
    f32 width;
    f32 endFactor;
    s16 maxLife;
} Vars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 fade;
    u8 pad9;
    s16 life;
    u32 color2;
    vu0_q head;
    vu0_q tail;
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
struct { f32 value; } particle_streak_tail_step_factor = { 1.35f };
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* Blends a streak's width over its life, moves its head and tail along it and fades it out. */
void particle_update_streak_width_blend(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q step;
    f32 t;

    if (timer_tick_short(&p->life) != 0) {
        particle_free(p);
        return;
    }
    t = (f32)p->life / (f32)vars->maxLife;
    p->head = vu0_set_w(p->head, vu0_w_float(vars->width * (vars->endFactor + (1.0f - vars->endFactor) * t)));
    p->vars.speed -= 0.014f;
    step = vu0_sub_xyz(p->head, p->tail);
    step = vu0_set_w(step, vu0_w_bits(0));
    {
        vu0_q scaled = vu0_resize_at(&step, p->vars.speed);

        step = scaled;
    }
    p->head = vu0_add_xyz(p->head, step);
    step = vu0_resize_at(&step, vars->speed * particle_streak_tail_step_factor.value);
    p->tail = vu0_add_xyz(p->tail, step);
    platform_carry_point(&p->head, &p->head, 0);
    platform_carry_point(&p->tail, &p->tail, 0);
    if (p->life < p->fade) {
        s32 alpha = (s32)((f32)p->life / (f32)p->fade * 127.0f) << 24;
        p->color = alpha | (p->color & 0xFFFFFF);
        p->color2 = alpha | (p->color2 & 0xFFFFFF);
    }
}
