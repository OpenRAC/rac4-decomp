/* cflags: @divpad */
/* RAC3 reference: OpenRAC/rac3-decomp func_003AAA00. */
#include "common.h"

/* C adapted from rac3-decomp func_003AAA00 (d66fd792). */
typedef struct AnimationKey {
    struct AnimationKey *next;
    u8 pad04[4];
    f32 time;
    f32 value[4];
} AnimationKey;

typedef struct {
    u8 pad00[0xC];
    AnimationKey *first;
    u32 count;
    s32 mode;
} AnimationTrack;

typedef struct {
    u8 pad00[8];
    AnimationTrack *track;
} AnimationTarget;

void func_004EF820(AnimationTarget *target, f32 *out, f32 time)
{
    AnimationKey *key, *previous;
    u32 i;
    f32 fraction;

    if (target->track->count == 0) {
        return;
    }
    if (target->track->count == 1) {
        out[0] = target->track->first->value[0];
        out[1] = target->track->first->value[1];
        out[2] = target->track->first->value[2];
        out[3] = target->track->first->value[3];
        return;
    }
    key = target->track->first;
    previous = key;
    for (i = 0; i < target->track->count; i++) {
        if (key->next != NULL && key->time <= time) {
            previous = key;
            key = key->next;
        } else {
            break;
        }
    }
    fraction = (time - previous->time) / (key->time - previous->time);
    switch (target->track->mode) {
    case 0:
    case 1:
        out[0] = (1.0f - fraction) * previous->value[0] + fraction * key->value[0];
        out[1] = (1.0f - fraction) * previous->value[1] + fraction * key->value[1];
        out[2] = (1.0f - fraction) * previous->value[2] + fraction * key->value[2];
        out[3] = (1.0f - fraction) * previous->value[3] + fraction * key->value[3];
        break;
    case 2:
        break;
    }
}
