/* cflags: -ffast-math */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 func_004756D0(f32 first, f32 last, f32 fraction);
extern f32 func_00475F00(f32 *a, f32 *b, s32 c, f32 d, f32 e, f32 f, f32 g);

// Copies the vector at arg 2, clamps v[1] to +/-0.5235988 and calls func_00475F00 twice.
void func_L01_004FBE58(s32 arg0, s32 arg1, u128 *v, f32 *a3, f32 *t0, f32 *t1, f32 *t2, s32 t3, f32 x) {
    u128 copy[1];
    f32 *p;
    f32 a;
    f32 b;
    f32 k0;
    f32 k1;
    f32 k2;
    f32 k3;
    f32 k4;
    f32 k5;
    f32 d;
    f32 hi;
    f32 lo;

    copy[0] = *v;
    p = (f32 *)copy;
    if (x < 1.0f) {
        b = x;
        a = func_004756D0(b, 1.0f, 0.5f);
    } else if (1.0f < x) {
        b = func_004756D0(x, 1.0f, 0.5f);
        a = x;
    } else {
        a = x;
        b = a;
    }
    if (t3 != 0) {
        k0 = b * 0.004848137f;
        k1 = b * 0.019392548f;
        k2 = a * 0.023271058f;
        k3 = b * 0.0014544411f;
        k4 = b * 0.0009696274f;
        k5 = a * 0.11635529f;
        lo = -0.5235988f;
        hi = 0.5235988f;
    } else {
        k0 = b * 0.0024240685f;
        k1 = b * 0.009696274f;
        k2 = a * 0.017453294f;
        k3 = k0;
        k4 = b * 0.0019392548f;
        k5 = a * 0.14544411f;
        lo = -0.5235988f;
        hi = 0.5235988f;
    }
    d = p[1];
    d = hi < d ? hi : d;
    d = lo > d ? lo : d;
    p[1] = d;
    func_00475F00(t1, t2, 0, d, k0, k1, k2);
    func_00475F00(a3, t0, 0, p[2], k3, k4, k5);
}
