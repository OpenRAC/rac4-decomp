/* cflags: -fno-opt-stack @divpad */
#include "common.h"

extern f32 func_00135878(f32);

/* Apply a symmetric cosine window, generating the weights with a recurrence. */
void func_0014A230__pal(f32 *values, s32 count, f32 a, f32 b)
{
    f32 *first = values;
    f32 *last = &values[count - 1];
    s32 half = count >> 1;
    f32 x = b;
    f32 c = func_00135878(6.283185307179586f / (f32)(count - 1));
    f32 y = c * b;
    f32 z;
    f32 w;
    s32 i;

    c += c;
    w = a - x;
    *first++ *= w;
    *last-- *= w;
    w = a - y;
    *first++ *= w;
    *last-- *= w;
    for (i = 2; i + 2 < half; i += 3) {
        z = c * y;
        z -= x;
        w = a - z;
        *first++ *= w;
        *last-- *= w;
        x = c * z;
        x -= y;
        w = a - x;
        *first++ *= w;
        *last-- *= w;
        y = c * x;
        y -= z;
        w = a - y;
        *first++ *= w;
        *last-- *= w;
    }
    if (i < half) {
        z = c * y;
        z -= x;
        w = a - z;
        *first++ *= w;
        *last-- *= w;
        if (++i < half) {
            x = c * z;
            x -= y;
            w = a - x;
            *first++ *= w;
            *last-- *= w;
        }
    }
    if (count & 1)
        *first *= a + b;
}
