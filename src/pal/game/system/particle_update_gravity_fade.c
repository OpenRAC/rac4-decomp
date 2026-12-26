/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    union {
        vu0_q q;
        struct {
            f32 x, y, z, w;
        } v;
    } velocity;
    f32 grow;
    u8 turn;
    u8 pad15;
    s16 weight;
    s32 to;
    s32 from;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 frame;
    u8 pad9;
    s16 time;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 color_mix_pal(s32, s32, f32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern void up_vector_on_magnetic_surface(s32, vu0_q *, vu0_q *);
extern s32 D_0021EEA8;

/* Moves a particle: fades its color, applies its velocity and gravity, and frees it at the end of its life. */
void particle_update_gravity_fade(Particle *p) {
    Vars *vars;
    vu0_q *position;
    vu0_q up;

    if (timer_tick_short(&p->time)) {
        particle_free(p);
        return;
    }
    vars = &p->vars;
    position = &p->position;
    p->color = color_mix_pal(vars->from, vars->to, (f32)p->time * vu0_load_f(&p->vars.velocity.v.w));
    p->position = vu0_add_xyz(p->position, p->vars.velocity.q);
    platform_carry_point(position, position, 0);
    if (D_0021EEA8 == 0) {
        p->vars.velocity.q = vu0_sub_z(p->vars.velocity.q, vu0_float_x((f32)vars->weight * 0.0078125f * 0.00040000002f));
    } else {
        up_vector_on_magnetic_surface(0, position, &up);
        up = vu0_resize_copy(up, -((f32)vars->weight * 0.0078125f * 0.00040000002f));
        p->position = vu0_add_xyz(p->position, up);
    }
    p->frame += vars->turn;
    p->size += vars->grow;
}
