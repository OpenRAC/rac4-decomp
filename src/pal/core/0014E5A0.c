/* cflags: -fno-opt-stack @divpad */
#include "common.h"

extern f32 func_00147DE0(f32 value);

// Samples arg0 every step entries through func_00147DE0 (at most 80 points plus the last entry),
// then rebuilds arg0 by linear interpolation between those points.
void func_0014E5A0__pal(f32 *arg0, s32 n, f32 step) {
    f32 buf[328];
    f32 *a;
    f32 *b;
    s32 *c;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    f32 t;

    count = (s32)((f32)(n - 1) / step);
    a = buf;
    t = 0.0f;
    if (++count > 80) {
        count = 80;
    }
    b = buf + count + 4;
    c = (s32 *)(buf + (count + 4) * 2);
    for (i = 0; i < count; i++) {
        k = (s32)(t + 0.5f);
        a[i] = func_00147DE0(arg0[k]);
        c[i] = k;
        b[i] = t;
        t += step;
    }
    a[count] = func_00147DE0(arg0[n - 1]);
    c[count] = n;
    b[count] = (f32)(n - 1);
    for (i = 1; i < count + 1; i++) {
        for (j = c[i - 1]; j < c[i]; j++) {
            arg0[j] = a[i - 1] + (a[i] - a[i - 1]) * ((f32)j - b[i - 1]) / (b[i] - b[i - 1]);
        }
    }
}
