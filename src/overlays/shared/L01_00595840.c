/* cflags: @divpad -O2 -G8 -ffast-math */
#include "common.h"

extern f32 sqrtf(f32);

/* Clamps *arg0 to +/- sqrt(2 * arg2 * arg1) when the sign and magnitude tests pass. */
void func_L01_00595840(f32 *arg0, f32 arg1, f32 arg2) {
    f32 v = *arg0;
    f32 t;
    f32 a;
    f32 lim;
    f32 lo;
    f32 r;

    if (v * arg1 <= 0.0f) {
        return;
    }
    if (arg1 == 0.0f) {
        return;
    }
    t = v * v;
    a = fabsf(arg1);
    t = t / arg2;
    if (a < t * 0.5f) {
        lim = (arg2 + arg2) * arg1;
        r = sqrtf(lim);
        lo = -r;
        r = (r < v) ? r : v;
        r = (r < lo) ? lo : r;
        *arg0 = r;
    }
}
