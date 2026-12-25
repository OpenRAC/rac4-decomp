/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad00[0x34];
    s32 duration;
    u8 pad38[0x18];
    f32 reciprocal;
} TimedTransition;

/* Set the clamped tick count and its reciprocal. */
void func_L01_0055D1C8(void *unused, TimedTransition **transition, s32 duration)
{
    s32 capped = duration < 256 ? duration : 255;
    s32 count = capped > 1 ? capped : 2;
    TimedTransition *data = *transition;

    data->duration = count;
    data->reciprocal = 1.0f / (f32)count;
}
