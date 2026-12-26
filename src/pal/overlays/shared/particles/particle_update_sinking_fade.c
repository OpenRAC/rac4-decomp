/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    f32 alpha;
    f32 turn;
    f32 rate;
} SinkingFadeVars;

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9;
    s16 life;
    f32 size;
    vu0_q position;
    SinkingFadeVars state;
} Particle;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

/* Fades in to a peak and out again while it grows, turns and sinks; frees itself once invisible or at its end. */
void particle_update_sinking_fade(Particle *p) {
    SinkingFadeVars *state = &p->state;

    state->alpha += state->rate * 0.0156000005f;
    if (state->alpha <= 0.0f || timer_tick_short(&p->life)) {
        particle_free(p);
    } else {
        if (0.22f <= state->alpha) {
            state->rate = -state->rate;
            state->alpha += state->rate * 0.0156000005f;
        }
        p->size += 9828.0f;
        p->color = (p->color & 0xFFFFFF) | ((s32)(state->alpha * 255.0f) << 24);
        state->turn += 0.014400001f;
        if (state->turn > 1.0f) {
            state->turn -= 1.0f;
        }
        p->angle = (s32)(state->turn * 255.0f);
        p->position = vu0_sub_z(p->position, vu0_const_x(0x3CA3D70A));
    }
}
