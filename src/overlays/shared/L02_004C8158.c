/* cflags: -ffast-math */
#include "common.h"

extern f32 D_0039AEB4[];

static __inline__ f32 max_f32(f32 a, f32 b)
{
    return a < b ? b : a;
}

static __inline__ f32 min_f32(f32 a, f32 b)
{
    return a > b ? b : a;
}

/* Steers *out toward +/-1/6 or 0 based on D_0039AEB4[0] with sign-dependent acceleration; adapted from PAL src/pal/overlays/shared/L02_004C9D20.c. */
void func_L02_004C8158(void *a0, u8 *obj, void *a2, f32 *out)
{
    f32 x;
    f32 step;
    f32 v;

    x = *(f32 *)(obj + 0x1C8);
    step = 0.001666666707f;
    if (x != 0.0f && x * *out < 0.0f) {
        step = 0.004166666884f;
    }
    if (D_0039AEB4[0] < 0.0f) {
        v = *out;
        if (v > 0.1666666716f) {
            *out = max_f32(v - 0.003333333414f, 0.1666666716f);
            return;
        }
        if (v < 0.0f) {
            *out = v + step;
        }
        *out = min_f32(*out + 0.006944444496f, 0.1666666716f);
    } else if (D_0039AEB4[0] > 0.0f) {
        v = *out;
        if (v < -0.1666666716f) {
            *out = min_f32(v + 0.003333333414f, -0.1666666716f);
            return;
        }
        if (v > 0.0f) {
            *out = v - step;
        }
        *out = max_f32(*out - 0.006944444496f, -0.1666666716f);
    } else if (*out > 0.0f) {
        *out = max_f32(*out - step, 0.0f);
    } else {
        *out = min_f32(*out + step, 0.0f);
    }
}
