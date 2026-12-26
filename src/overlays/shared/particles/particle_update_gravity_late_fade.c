/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    s32 frames;
    u8 spin;
    u8 pad15[7];
    f32 gravity;
} Data;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    u8 padC[4];
    vu0_q position;
    Data data;
} Particle;

f32 str_fff = 0.9f;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Damps and moves the particle under gravity, keeps its alpha until the last frames and then fades
   it out. */
void particle_update_gravity_late_fade(Particle *particle)
{
    Data *data = &particle->data;
    vu0_q velocity = data->velocity;
    vu0_q position;

    velocity = vu0_scale_xyz(velocity, vu0_load_x(str_fff));
    data->velocity = velocity;
    velocity = vu0_sub_z(velocity, vu0_load_x(data->gravity));
    position = vu0_add_xyz(particle->position, velocity);
    data->velocity = velocity;
    particle->position = position;
    if (particle->life < data->frames) {
        particle->color = ((s32)((f32)particle->life / (f32)data->frames * 64.0f) << 24) | 0x808080;
    } else {
        particle->color = 0x40808080;
    }
    particle->angle += data->spin;
    if (timer_tick_short(&particle->life)) {
        particle_free(particle);
    }
}
