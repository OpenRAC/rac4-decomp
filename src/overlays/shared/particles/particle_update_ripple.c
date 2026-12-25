/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q vel;
    f32 growth;
    f32 *surface_height;
} RippleData;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    vu0_q pos;
    RippleData q;
} RippleParticle;

f32 ripple_height_offset[1] = { 0.02f };
extern void particle_free(RippleParticle *);

static __inline__ s32 outside(vu0_q pos) {
    s32 out = 0;
    if (vec_x(pos) < 2.0f || vec_x(pos) > 1021.0f || vec_y(pos) < 2.0f || vec_y(pos) > 1021.0f || vec_z(pos) < 2.0f || vec_z(pos) > 1021.0f) {
        out = 1;
    }
    return out & 0xFF;
}

/* Moves and grows a water ripple, keeps it just above its surface, fades it and frees it. */
void particle_update_ripple(RippleParticle *particle) {
    RippleData *vars = &particle->q;
    particle->pos = vu0_add_xyz(particle->pos, vars->vel);
    if (outside(particle->pos)) {
        particle_free(particle);
        return;
    }
    particle->size += vars->growth;
    particle->roll++;
    if (vars->surface_height != 0) {
        particle->pos = vu0_set_zf(particle->pos, *vars->surface_height + ripple_height_offset[0]);
    }
    particle->life--;
    if (particle->life == 0) {
        particle->color += 0xFF000000;
        particle->life = 4;
    }
    if ((particle->color & 0xFF000000) == 0) {
        particle_free(particle);
    }
}
