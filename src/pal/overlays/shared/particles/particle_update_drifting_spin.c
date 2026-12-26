/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    s32 from;
    s32 to;
    s16 grow;
    s16 base;
    s32 total;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    Motion motion;
} Particle;

extern vu0_q particle_drift_velocity;
vu0_q *particle_drift_velocity_ptr[1] = { &particle_drift_velocity };
extern s32 particle_color_mix(s32, s32, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Grows the particle, damps its velocity, moves it with the drift, spins and recolours it, then frees it when done. */
void particle_update_drifting_spin(Particle *p) {
    Motion *motion = &p->motion;

    p->size = (f32)(motion->grow * (motion->total - p->life) / motion->total + motion->base) * 1000.0f;
    motion->velocity = vu0_scale_lit(motion->velocity, 0.976f);
    p->position = vu0_add_xyz(p->position, motion->velocity);
    p->position = vu0_add_xyz(p->position, *particle_drift_velocity_ptr[0]);
    p->angle++;
    p->color = particle_color_mix(motion->to, motion->from, (f32)p->life / (f32)motion->total);
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    }
}
