/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct { vu0_q q; } Quad;

/* The length of a vector over all four lanes. */
static __inline__ f32 length4(Quad v) {
    s32 acc;
    vu0_q ones, *at = &v.q;

    ones = vu0_ones();
    return sqrt_asm(vu0_read_x(vu0_sum4_acc(vu0_square(*at), ones, acc)));
}

extern f32 math_sin(f32);
extern void quat_multiply(vu0_q *, const Quad *, const Quad *);

/* The quaternion of a turn about an axis, given the sine of half the angle: the axis at that length, the cosine in w. */
static __inline__ vu0_q quat_of_sine(Quad axis, f32 sine) {
    s32 acc;
    s32 word = vu0_word(sine);
    vu0_q scale = vu0_word_x(word);
    vu0_q ones, sum, cosine;
    u64 high;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
    vu0_w_high(high, sqrt_asm(1.0f - sine * sine));
    sum = vu0_sum4_after(vu0_mul(axis.q, axis.q), ones, acc, word, scale, high);
    cosine = vu0_upper(high);
    return vu0_set_w(vu0_resize4_by(axis.q, scale, sum), vu0_w_float(vec_w_r(cosine)));
}

/* The product of two quaternions. */
static __inline__ vu0_q product(const Quad *a, const Quad *b) {
    vu0_q out;

    quat_multiply(&out, a, b);
    return out;
}

/* Adds a spin to a turn, at most 0.75 degrees a step and 1.5 degrees in all. */
void quat_add_limited_spin(s32 unused, Quad *turn, Quad *spin) {
    Quad v = *spin;
    Quad now;
    f32 half = length4(v) * 0.5f;
    f32 step = math_sin(0.015707964f);
    f32 most = math_sin(0.03141593f);

    if (step < half) {
        half = step;
    }
    {
        Quad part, old;

        part.q = quat_of_sine(v, half);
        old = *turn;
        now.q = product(&old, &part);
    }
    *turn = now;
    if (most < length4(now)) {
        turn->q = quat_of_sine(*turn, most);
    }
}
