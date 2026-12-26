/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 color;
    u8 frame;
    u8 pad9[3];
    f32 angle;
    vu0_q position;
    vu0_q speed;
    u8 step;
} Particle;

extern void particle_free(Particle *);

/* Moves a particle that slows down and turns, and removes it when it has faded. */
void particle_update_slow_turn_fade(Particle *particle) {
    particle->speed = vu0_scale_xyz(particle->speed, vu0_const_x(0x3F79999A));
    particle->position = vu0_add_xyz(particle->position, particle->speed);
    particle->angle += 14700.0f;
    particle->frame += particle->step;
    particle->color += 0xFE000000;
    if (particle->color < 0) {
        particle_free(particle);
    }
}
