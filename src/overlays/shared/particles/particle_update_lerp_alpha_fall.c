/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 gravity;
    f32 size_step;
    u8 alpha_step;
    u8 spin;
} LerpFallData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 roll;
    u8 b9;
    s16 life;
    f32 size;
    vu0_q pos;
    LerpFallData q;
} LerpFallParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(LerpFallParticle *);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Changes its alpha, moves by its velocity, falls, turns and grows; frees itself at the end. */
void particle_update_lerp_alpha_fall(LerpFallParticle *particle) {
    LerpFallData *data = &particle->q;
    if (timer_tick_short(&particle->life) != 0) {
        particle_free(particle);
        return;
    }
    particle->color = (particle->color & 0xFFFFFF) | (((particle->color >> 24) + data->alpha_step) << 24);
    particle->pos = vu0_add_xyz(particle->pos, join(vu0_load_pair(data->f0, data->f4), vu0_load_pair(data->f8, 0)));
    particle->roll += data->spin;
    particle->size += data->size_step;
    data->f8 = data->f8 - data->gravity;
}
