/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct DampedFadeData {
    vu0_q velocity;
    f32 f10;
    f32 f14;
} DampedFadeData;

typedef struct CountdownFadeParticle {
    u8 pad0[0x4];
    u32 color;
    u8 f8;
    u8 pad9;
    s16 life_frames;
    f32 fC;
    vu0_q position;
    DampedFadeData f20;
} CountdownFadeParticle;

extern void particle_free(void *);

/* Moves by the velocity, damps f34 into f30, counts fA down and fades the colour with it. */
void particle_update_damped_countdown_fade(CountdownFadeParticle *o)
{
    vu0_q pos = o->position;
    vu0_q vel = o->f20.velocity;
    DampedFadeData *p;
    s32 n;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(pos) : "0"(pos), "j"(vel));
    o->position = pos;
    o->fC += 5880.0f;
    p = &o->f20;
    p->f14 *= 0.98f;
    p->f10 += p->f14;
    o->f8 = p->f10;
    o->life_frames--;
    if (o->life_frames <= 0) {
        particle_free(o);
    }
    n = o->life_frames;
    if (n > 0x40) {
        o->color = ((0x80 - n) << 24) | 0x808080;
    } else {
        o->color = (n << 24) | 0x808080;
    }
}
