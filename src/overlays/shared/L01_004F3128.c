#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xC8];
    s16 ids[(0x270 - 0xC8) / 2];
    vu0_q rows[4]; /* z is the time from which the entry counts */
    u8 pad2B0[4];
    f32 times[4];
} Object;

extern s32 func_L01_004F3100(s32);

static inline s32 past(f32 time, const vu0_q *row)
{
    s32 result = 1;

    if (!(time + 16.1f < vu0_lane_z(*row))) {
        result = 0;
    }
    return result;
}

/* Tells whether the entry of the object's slot may be used. */
s32 func_L01_004F3128(Object *object, s32 index, s32 *override)
{
    if (func_L01_004F3100(override ? *override : object->ids[index]) == 0) {
        return 0;
    }
    if (object->times[index] > 0.0f) {
        u8 early = past(object->times[index], &object->rows[index]);
        if (early) {
            return 0;
        }
    }
    return 1;
}
