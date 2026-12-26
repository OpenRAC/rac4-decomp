/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u32 f0, color;
    u8 age;
    u8 pad9;
    s16 ticks;
    f32 fC;
    vu0_q position, velocity;
    f32 f30;
} HalfRateFadeParticle;

extern void particle_free(void *);

/* Advance the particle and drop its alpha one step every two ticks. */
void particle_update_half_rate_fade(HalfRateFadeParticle *particle) {
    vu0_q position;
    particle->fC += particle->f30;
    __asm__("vadd.xyz %0, %1, %2"
        : "=j"(position) : "0"(particle->position), "j"(particle->velocity));
    particle->position = position;
    particle->age++;
    if (--particle->ticks == 0) {
        particle->ticks = 2;
        particle->color -= 0x1000000;
    }
    if (!(particle->color & 0xFF000000)) {
        particle_free(particle);
    }
}


