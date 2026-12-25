/* cflags: @divpad */
#include "common.h"

/* Scale the samples down if their sum exceeds 32767. */
void func_001505B0__pal(s32 count, f32 *samples)
{
    f32 scale = 1.0f;
    f32 sum = 0.0f;
    if (count > 0) {
        f32 *cursor = samples;
        s32 remaining = count;

        do {
            sum += *cursor++;
        } while (--remaining != 0);
    }
    if (sum > 32767.0f) {
        scale = 32767.0f / sum;
    }
    while (count-- > 0) {
        *samples++ *= scale;
    }
}
