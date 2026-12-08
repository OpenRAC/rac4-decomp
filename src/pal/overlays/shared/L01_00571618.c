#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
} Type1;

extern f32 func_00454158(f32);

f32 func_L01_00571618(f32 a, f32 b, Type1 *p)
{
    f32 d;
    f32 t;
    f32 s;

    if (a < 0.0f) {
        return func_L01_00571618(-a, -b, p);
    }
    d = a - b;
    if (__builtin_fabsf(d) < 3.1415927f) {
        if (b < 0.0f) {
            t = func_L01_00571618(a, 0.0f, p);
            return t + p->f0 * func_L01_00571618(-b, 0.0f, p);
        }
        if (a < b) {
            return p->f0 * func_L01_00571618(b, a, p);
        }
    } else {
        t = func_L01_00571618(3.1415927f, a, p);
        return p->f0 * t + func_L01_00571618(3.1415927f, -b, p);
    }
    s = func_00454158((3.1415927f - a) * 0.5f);
    s = s - func_00454158((3.1415927f - b) * 0.5f);
    s = s + s;
    return p->f4 * (d + s);
}
