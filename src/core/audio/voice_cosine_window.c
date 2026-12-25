/* cflags: -fno-opt-stack @divpad */
#include "common.h"
#include "names/core.h"

extern f32 func_00135878(f32);

/* Apply a symmetric cosine window, generating the weights with a recurrence. */
void voice_cosine_window(f32 *values, s32 count, f32 base, f32 amplitude)
{
    f32 *first = values;
    f32 *last = &values[count - 1];
    s32 half = count >> 1;
    f32 x = amplitude;
    f32 cosine = func_00135878(6.283185307179586f / (f32)(count - 1));
    f32 y = cosine * amplitude;
    f32 z;
    f32 w;
    s32 i;

    cosine += cosine;
    w = base - x;
    *first++ *= w;
    *last-- *= w;
    w = base - y;
    *first++ *= w;
    *last-- *= w;
    for (i = 2; i + 2 < half; i += 3) {
        z = cosine * y;
        z -= x;
        w = base - z;
        *first++ *= w;
        *last-- *= w;
        x = cosine * z;
        x -= y;
        w = base - x;
        *first++ *= w;
        *last-- *= w;
        y = cosine * x;
        y -= z;
        w = base - y;
        *first++ *= w;
        *last-- *= w;
    }
    if (i < half) {
        z = cosine * y;
        z -= x;
        w = base - z;
        *first++ *= w;
        *last-- *= w;
        if (++i < half) {
            x = cosine * z;
            x -= y;
            w = base - x;
            *first++ *= w;
            *last-- *= w;
        }
    }
    if (count & 1)
        *first *= base + amplitude;
}
