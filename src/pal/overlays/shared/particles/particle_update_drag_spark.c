/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 fade, f9;
    s16 time;
    u32 fC;
    vu0_q position;
    struct { f32 x, y, z, drag; } previous;
    vu0_q velocity;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Move a spark, leave its trail and fade it out. */
void particle_update_drag_spark(Particle *particle)
{
    if (timer_tick_short(&particle->time)) {
        particle_free(particle);
    } else {
        f32 drag, trail;

        particle->position = vu0_add_xyz(particle->position, particle->velocity);
        drag = vu0_load_f(&particle->previous.drag);
        trail = 2.0f;
        if (drag != 0.98800004f)
            trail = 3.0f;
        particle->velocity = vu0_scale_x(particle->velocity, vu0_float_here(drag));
        particle->velocity = vu0_scale_y(particle->velocity, vu0_float_here(drag));
        particle->velocity = vu0_sub_z(particle->velocity, vu0_float_here(vec_w(particle->velocity)));
        *(vu0_q *)&particle->previous = vu0_sub_xyz(particle->position, vu0_scale_xyz(particle->velocity, vu0_float_here(trail)));
        *(vu0_q *)&particle->previous = vu0_set_w(*(vu0_q *)&particle->previous, vu0_w_float(drag));
        if (particle->time < particle->fade) {
            f32 part = (f32)particle->time / (f32)particle->fade;
            u32 alpha = (s32)(part * 128.0f) << 24;

            particle->color = alpha | (particle->color & 0xFFFFFF);
            alpha = (s32)(part * 96.0f) << 24;
            particle->fC = alpha | (particle->fC & 0xFFFFFF);
        }
    }
}
