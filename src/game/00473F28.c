/* cflags: -ffast-math @divpad */
#include "common.h"
#include "vu0.h"

/* Based on OpenRAC/rac3-decomp PAL func_L01_004EA4E0 in
 * src/levels/shared/L01_004453B8.c. A repeated root only updates the
 * first output. Negative discriminants still produce both values. */
s32 func_00473F28(f32 *larger, f32 *smaller, f32 a, f32 b, f32 c)
{
    f32 root, first, second, stored, negB, d;
    f32 ac = a * 4.0f;

    d = b * b - ac * c;
    if (d == 0.0f) {
        *larger = -b / (a + a);
        return 1;
    }

    do {
        negB = -b;
    } while (0);
    root = fabs_asm(d);
    root = __builtin_sqrtf(root);
    first = (negB + root) / (a + a);
    second = (negB - root) / (a + a);
    *larger = first;
    *smaller = second;
    stored = *larger;
    if (stored < second) {
        *smaller = stored;
        *larger = second;
    }
    return d > 0.0f ? 2 : 0;
}
