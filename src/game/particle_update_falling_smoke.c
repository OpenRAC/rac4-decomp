/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 x, y, z;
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

extern s32 D_0021EE28;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void up_vector_on_magnetic_surface(s32, vu0_q *, vu0_q *);
extern void platform_carry_point(vu0_q *, vu0_q *, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Drifts while it falls along the local down direction, brightens, turns and grows; frees itself at the end. */
void particle_update_falling_smoke(Particle *p) {
    vu0_q down;

    if (timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        Vars *vars = &p->vars;

        p->color = (p->color & 0xFFFFFF) | (((p->color >> 24) + vars->fade) << 24);
        p->position = vu0_add_xyz(p->position, join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0)));
        platform_carry_point(&p->position, &p->position, 0);
        if (D_0021EE28 == 0) {
            vars->z -= vars->gravity;
        } else {
            up_vector_on_magnetic_surface(0, &p->position, &down);
            down = vu0_resize_copy(down, -vars->gravity);
            p->position = vu0_add_xyz(p->position, down);
        }
        p->angle += vars->spin;
        p->size += vars->growth;
    }
}
