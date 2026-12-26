#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q first;
    vu0_q second;
    s32 frame0;
    s32 frame1;
    s32 field28;
    u8 pad2C[4];
    vu0_q field30[4];
    vu0_q positions[3];
    vu0_q fieldA0[2];
    u8 padC0[0x34];
    s32 times[3];
    u8 pad100[0x30];
    s32 state[3];
    u8 pad13C[8];
    s32 duration;
    s32 active;
    u8 pad14C[0xC];
    s32 indices[2];
} History;

/* Seed all five vectors from the same sample and backdate the history. */
void vehicle_net_history_reset(History *h, const vu0_q *value, s32 frame)
{
    h->duration = 30;
    h->state[1] = h->state[0] = h->state[2] = 0;

    h->first = *value;
    h->second = *value;
    h->frame0 = frame - 32;
    h->frame1 = frame - 31;
    h->field28 = 0;

    qzero_f4(&h->field30[0]);
    qzero_f4(&h->field30[1]);
    qzero_f4(&h->field30[2]);
    qzero_f4(&h->field30[3]);
    qzero_f4(&h->fieldA0[0]);
    qzero_f4(&h->fieldA0[1]);

    h->positions[0] = *value;
    h->positions[1] = *value;
    h->positions[2] = *value;
    h->times[2] = h->times[1] = h->times[0] = frame - 30;
    h->indices[0] = h->indices[1] = -1;
    h->active = 1;
}
