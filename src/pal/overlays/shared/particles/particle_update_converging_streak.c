/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
} Moby;

typedef struct {
    Moby *moby;
} Data;

typedef struct {
    u8 pad0[0xA];
    s16 life;
    u8 padC[4];
    vu0_q head;
    vu0_q tail;
    Data data;
} Effect;

f32 D_L00_0021ED80 = 0.93f;
f32 D_L00_0021ED84 = 0.929f;
extern s32 timer_tick_short(s16 *);
extern void particle_free(void *);

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Moves an end toward the moby. */
static __inline__ void pull(vu0_q *end, Data *data, vu0_q rate) {
    vu0_q target = data->moby->position;

    *end = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(target, *end), rate), target);
}

/* Whether the ends are together or the streak has reached the moby. */
static __inline__ s32 has_met(Effect *effect, Data *data) {
    s32 met = 0;

    if (length(vu0_sub_xyz(effect->head, effect->tail)) < 0.1f || length(vu0_sub_xyz(effect->head, data->moby->position)) < 1.0f) {
        met = 1;
    }
    return (u8)met;
}

/* Pulls both ends of the streak toward its moby; frees it when they meet. */
void particle_update_converging_streak(Effect *effect) {
    Data *data = &effect->data;

    if (data->moby == 0 || data->moby->state == 0xFE || data->moby->state == 0xFD || timer_tick_short(&effect->life)) {
        particle_free(effect);
        return;
    }
    pull(&effect->head, data, vu0_float_x((D_L00_0021ED80 - 1.0f) * 1.2f + 1.0f));
    pull(&effect->tail, data, vu0_float_x((D_L00_0021ED84 - 1.0f) * 1.2f + 1.0f));
    if (has_met(effect, data)) {
        particle_free(effect);
    }
}
