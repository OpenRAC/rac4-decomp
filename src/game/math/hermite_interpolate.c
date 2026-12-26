/* cflags: -G0 */
/* C adapted from rac3-decomp func_003AF658 (NTSC-U func_003AF4B8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 str_math_util_cpp[];
extern u8 hermite_interpolate_assert_expression[];
extern void libc_assert_fail(void *, s32, void *);
/* Cubic Hermite interpolation between p0 and p1 with tangents m0 and m1 at t; asserts when t is
   outside 0 to 1. */
f32 hermite_interpolate(f32 t, f32 p0, f32 m0, f32 m1, f32 p1) {
    f32 t2, t3;
    if (!(t >= 0.0f && t <= 1.0f)) {
        libc_assert_fail(str_math_util_cpp, 0x24, hermite_interpolate_assert_expression);
    }
    t2 = t * t;
    t3 = t2 * t;
    p0 *= 1.0f + (2.0f * t3 - 3.0f * t2);
    m0 *= t3 - 2.0f * t2 + t;
    m1 *= t3 - t2;
    p1 *= -(2.0f * t3) + 3.0f * t2;
    return p0 + m0 + m1 + p1;
}
