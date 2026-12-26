/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z;
    f32 lift;
    u8 spin;
    u8 red;
    u8 green;
    u8 blue;
    f32 growth;
    f32 damping;
    s16 full_life;
    s16 alpha;
} Vars;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Fades over its life, drifts, is pushed along the local up direction and slowed down; frees itself at the end. */
void particle_update_up_drift(Particle *p) {
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        Vars *vars = &p->vars;
        vu0_q velocity;
        vu0_q position;
        vu0_q up;
        vu0_q next;

        f32 left = (f32)p->life / (f32)vars->full_life;

        p->color = ((s32)(vars->alpha * left) << 24) | (vars->blue << 16) |
                   (vars->green << 8) | vars->red;
        velocity = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));
        position = vu0_add_xyz(p->position, velocity);
        p->position = position;
        if (vec_w_word(position) != 0) {
            if (vec_w(position) == 2.0f) {
                platform_carry_point(&p->position, &p->position, 0);
            }
            p->position = vu0_set_w(p->position, vu0_w_const(0x4000));
        }
        up = gravity_get_direction(p->position, 0);
        up = vu0_scale_xyz(up, vu0_load_x(vars->lift));
        next = vu0_scale_xyz(vu0_add_xyz(velocity, up), vu0_load_x(vars->damping));
        vars->x = vec_x(next);
        vars->y = vec_y(next);
        vars->z = vec_z(next);
        p->angle += vars->spin;
        p->size += vars->growth;
    }
}
