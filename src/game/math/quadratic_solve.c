/* cflags: -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Based on OpenRAC/rac3-decomp PAL func_L01_004EA4E0 in
 * src/levels/shared/L01_004453B8.c. A repeated root only updates the
 * first output. Negative discriminants still produce both values. */
s32 quadratic_solve(f32 *larger, f32 *smaller, f32 a, f32 b, f32 c)
{
    f32 root, first, second, stored, negated_b, discriminant;
    f32 ac = a * 4.0f;

    discriminant = b * b - ac * c;
    if (discriminant == 0.0f) {
        *larger = -b / (a + a);
        return 1;
    }

    do {
        negated_b = -b;
    } while (0);
    root = fabs_asm(discriminant);
    root = __builtin_sqrtf(root);
    first = (negated_b + root) / (a + a);
    second = (negated_b - root) / (a + a);
    *larger = first;
    *smaller = second;
    stored = *larger;
    if (stored < second) {
        *smaller = stored;
        *larger = second;
    }
    return discriminant > 0.0f ? 2 : 0;
}
