/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    vu0_q velocity;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Fades and shrinks with the life left over the total in the velocity's w, and moves by the velocity. */
void particle_update_shrinking_fade(Particle *p) {
    vu0_q velocity = p->velocity;
    f32 f = (f32)p->life / vec_w(velocity);

    velocity = vu0_set_w(velocity, vu0_w_bits(0));
    p->color = ((s32)(f * 38.0f) << 24) | 0x808080;
    p->angle = (s32)(f * 33.0f);
    p->position = vu0_add_xyz(p->position, velocity);
    if (timer_tick_short(&p->life)) {
        particle_free(p);
    }
}
