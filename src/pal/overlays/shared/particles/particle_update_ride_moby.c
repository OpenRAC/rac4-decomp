/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;
typedef struct {
    vu0_q offset;
    f32 velocity[3];
    Moby *moby;
} MobyRelativeData;
typedef struct {
    u8 pad0[4];
    s32 color;
    u8 pad8[2];
    s16 life;
    f32 size;
    vu0_q pos;
    MobyRelativeData q;
} MobyRelativeParticle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(MobyRelativeParticle *);
extern s32 func_00454480(s32, s32, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A velocity of three floats as a vector with w = 0. */
static __inline__ vu0_q load_xyz(f32 *v) {
    return join(vu0_load_pair(v[0], v[1]), vu0_load_pair(v[2], 0));
}

/* Moves by its velocity, relative to an object if it has one, and fades out; frees itself at the end. */
void particle_update_ride_moby(MobyRelativeParticle *particle) {
    MobyRelativeData *data = &particle->q;

    if (data->moby != NULL) {
        data->offset = vu0_add_xyz(data->offset, load_xyz(data->velocity));
        particle->pos = vu0_add_apart_xyz(data->moby->position, data->offset);
    } else {
        particle->pos = vu0_add_xyz(particle->pos, load_xyz(data->velocity));
    }
    if (timer_tick_short(&particle->life) != 0) {
        particle_free(particle);
        return;
    }
    if (data->moby != NULL) {
        particle->color = func_00454480(particle->color & 0xFFFFFF, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    } else {
        particle->color = func_00454480(0, particle->color, (f32)(particle->life - 1) / (f32)particle->life);
    }
}
