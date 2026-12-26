/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[4];
    u32 color;
    u8 frame;
    u8 pad09;
    s16 timer;
    f32 size;
    vu0_q position;
    vu0_q speed;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Moves a particle that slows down, falls, fades and grows, until its time or its colour runs out. */
void particle_update_rising_slow_grow(Particle *p) {
    p->speed = vu0_scale_xyz(p->speed, vu0_const_x(0x3F733333));
    p->speed = vu0_add_z(p->speed, vu0_const_x(0x3B03126F));
    p->position = vu0_add_xyz(p->position, p->speed);
    p->color += 0xFE000000;
    if ((p->color & 0xFF000000) - 1 > 0x5EFFFFFF || timer_tick_short(&p->timer)) {
        particle_free(p);
        return;
    }
    p->frame++;
    p->size += (210000.0f - p->size) * 0.07f;
}
