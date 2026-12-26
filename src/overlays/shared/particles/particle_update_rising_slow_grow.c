/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

typedef struct {
    u8 pad0[4];
    u32 rgba;
    u8 count;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q pos;
    vu0_q velocity;
} Particle;

/* Slows the particle's velocity, lets it rise, moves it, fades it and grows it until its time runs out. */
void particle_update_rising_slow_grow(Particle *p) {
    u32 rgba;
    f32 size;

    p->velocity = vu0_scale_xyz(p->velocity, vu0_lit_x(0.95f));
    p->velocity = vu0_add_z(p->velocity, vu0_lit_x(0.0013888889f));
    p->pos = vu0_add_xyz(p->pos, p->velocity);
    p->rgba += 0xFE000000;
    rgba = p->rgba;
    if ((rgba & 0xFF000000) - 1 > 0x5EFFFFFF || timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        size = p->size;
        p->count++;
        p->size = size + (210000.0f - size) * 0.07f;
    }
}
