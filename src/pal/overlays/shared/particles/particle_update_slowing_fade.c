/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 growth;
    f32 alpha;
} State;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    State state;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Grows, turns, drifts and slows down while fading out; frees itself once invisible or at its end. */
void particle_update_slowing_fade(Particle *p) {
    State *state = &p->state;
    f32 alpha;

    if (timer_tick_short(&p->life) != 0) {
        goto kill;
    }
    p->size += state->growth;
    p->angle++;
    alpha = state->alpha - 0.012f;
    state->alpha = alpha > 0.0f ? alpha : 0.0f;
    p->color &= 0xFFFFFF;
    p->color |= (s32)(state->alpha * 255.0f) << 24;
    if (state->alpha <= 0.0f) {
    kill:
        particle_free(p);
    } else {
        p->position = vu0_add_xyz(p->position, p->state.velocity);
        p->state.velocity = vu0_scale_xyz(p->state.velocity, vu0_const_x(0x3F79DB23));
    }
}
