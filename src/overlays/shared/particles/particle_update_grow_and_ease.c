/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

typedef struct {
    s32 x, y, z;
    s32 color;
    u8 spin;
    u8 total;
    u8 alpha;
    u8 phase;
    f32 start;
    f32 end;
    f32 speed;
} Data;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Data data;
} Particle;

extern void platform_carry_point(void *, void *, s32);
extern s32 color_mix(s32, s32, f32);
extern f32 math_ease_out_quad(f32);
extern f32 math_square(f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Grows and changes colour while its movement eases out, then fades and frees itself. */
void particle_update_grow_and_ease(Particle *p) {
    Data *vars = &p->data;
    vu0_q value = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0.0f));
    vu0_q velocity[1];
    vu0_q step;
    f32 age;
    f32 ease;

    velocity[0] = value;
    platform_carry_point(&p->position, &p->position, 0);
    age = 1.0f - (f32)p->life / (f32)vars->total;
    if (vars->phase == 0) {
        p->color = color_mix(0x103080, vars->color, age) | (vars->alpha << 24);
        p->size = vars->start + (vars->end - vars->start) * age;
        ease = math_ease_out_quad(age);
        step = vu0_scale_xyz(vu0_from_quad(value), vu0_float_x(vars->speed * ease));
    } else {
        f32 fade = math_square(age);
        f32 alpha = vars->alpha;
        p->color = vars->color | ((s32)(alpha - alpha * fade) << 24);
        /* FAKEMATCH: a barrier; velocity is spilled over the call, and without it the scheduler loads it before the colour is stored. */
        __asm__("");
        step = vu0_scale_xyz(velocity[0], vu0_load_x(vars->speed));
    }
    p->position = vu0_add_xyz(step, p->position);
    p->angle += vars->spin;
    if (timer_tick_short(&p->life)) {
        if (vars->phase == 0) {
            vars->phase = 1;
            vars->total = 20;
            p->life = 20;
        } else {
            particle_free(p);
        }
    }
}
