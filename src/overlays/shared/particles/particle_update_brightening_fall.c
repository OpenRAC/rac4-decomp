/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 gravity;
    f32 growth;
    u8 fade;
    u8 spin;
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
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Brightens, drifts while falling, turns and grows; frees itself at the end of its life. */
void particle_update_brightening_fall(Particle *p) {
    vu0_q velocity;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        Vars *vars = &p->vars;
        p->color = (p->color & 0xFFFFFF) | (((p->color >> 24) + vars->fade) << 24);
        velocity = join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0));
        p->position = vu0_add_xyz(p->position, velocity);
        platform_carry_point(&p->position, &p->position, 0);
        vars->z -= vars->gravity;
        p->angle += vars->spin;
        p->size += vars->growth;
    }
}
