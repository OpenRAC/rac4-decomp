/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q vel;
    u8 pad10[4];
    s16 life;
    u8 spin;
    u8 pad17[5];
    f32 phase;
} Vars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9;
    s16 timer;
    u8 padC[4];
    vu0_q pos;
    Vars vars;
} Particle;

extern void platform_carry_point(vu0_q *, vu0_q *, s32);
extern f32 angle_add(f32, f32);
extern f32 math_sin(f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern s32 game_frame_count[1];
extern vu0_q D_0022C880[];


/* Updates a particle: damps and pulls its velocity, wobbles it every tenth tick and fades it over the last part of its life. */
void particle_update_wobbling_drift(Particle *p)
{
    Vars *vars = &p->vars;
    vu0_q v;

    platform_carry_point(&p->pos, &p->pos, 0);
    v = vu0_scale_xyz(vars->vel, vu0_const_x(0x3F666666));
    vars->vel = v;
    v = vu0_sub_z(v, vu0_float_x(vec_w(v)));
    vars->vel = v;
    p->pos = vu0_add_xyz(p->pos, v);
    if (game_frame_count[0] % 10 == 0) {
        f32 phase = angle_add(vars->phase, 1.0f);
        f32 strength;

        vars->phase = phase;
        strength = math_sin(phase) * 0.0075f;
        { vu0_q pull = vu0_resize_copy(D_0022C880[0], strength); vars->vel = vu0_add_xyz(vars->vel, pull); }
    }
    if (vars->life >= 160) {
        if (p->timer < vars->life) {
            p->color = ((s32)((f32)p->timer / (f32)vars->life * 128.0f) << 24) | 0x353535;
        } else {
            p->color = 0x9F353535;
        }
    } else {
        if (p->timer < vars->life) {
            p->color = ((s32)((f32)p->timer / (f32)vars->life * 64.0f) << 24) | 0x909090;
        } else {
            p->color = 0x40909090;
        }
    }
    p->angle += vars->spin;
    if (timer_tick_short(&p->timer)) {
        particle_free(p);
    }
}
