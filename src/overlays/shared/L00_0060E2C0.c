/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"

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

f32 D_0021ED00 = 0.93f;
f32 D_0021ED04 = 0.929f;
extern s32 func_00453508(s16 *);
extern void func_00490AC8(void *);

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
void func_L00_0060E2C0(Effect *effect) {
    Data *data = &effect->data;

    if (data->moby == 0 || data->moby->state == 0xFE || data->moby->state == 0xFD || func_00453508(&effect->life)) {
        func_00490AC8(effect);
        return;
    }
    pull(&effect->head, data, vu0_load_x(D_0021ED00));
    pull(&effect->tail, data, vu0_load_x(D_0021ED04));
    if (has_met(effect, data)) {
        func_00490AC8(effect);
    }
}
