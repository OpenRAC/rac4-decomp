/* cflags: -ffast-math */
#include "common.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern f32 D_0039AEB4[];

void func_L02_004C9D20(void *a0, u8 *obj, void *a2, f32 *out)
{
    f32 x;
    f32 step;
    f32 v;

    x = *(f32 *)(obj + 0x1C8);
    step = 0.00240000011f;
    if (x != 0.0f && x * *out < 0.0f) {
        step = 0.00600000005f;
    }
    if (D_0039AEB4[0] < 0.0f) {
        v = *out;
        if (v > 0.200000018f) {
            *out = MAX(v - 0.00480000023f, 0.200000018f);
            return;
        }
        if (v < 0.0f) {
            *out = v + step;
        }
        *out = MIN(*out + 0.0100000007f, 0.200000018f);
    } else if (D_0039AEB4[0] > 0.0f) {
        v = *out;
        if (v < -0.200000018f) {
            *out = MIN(v + 0.00480000023f, -0.200000018f);
            return;
        }
        if (v > 0.0f) {
            *out = v - step;
        }
        *out = MAX(*out - 0.0100000007f, -0.200000018f);
    } else if (*out > 0.0f) {
        *out = MAX(*out - step, 0.0f);
    } else {
        *out = MIN(*out + step, 0.0f);
    }
}
