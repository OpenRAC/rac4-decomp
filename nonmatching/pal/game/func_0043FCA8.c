/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 30/564 (11 words differ).
 * Check: python3 tools/check_func.py --version pal func_0043FCA8 nonmatching/pal/game/func_0043FCA8.c --diff */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct { vu0_q q; } Quad;

extern f32 func_00454158(f32);
extern void func_00453CB8(vu0_q *, const Quad *, const Quad *);

/* The length of a vector over all four lanes. */
static __inline__ f32 length4(Quad v) {
    s32 acc;
    f32 *at = (f32 *)&v;

    { vu0_q ones; __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones)); return sqrt_asm(vu0_read_x(vu0_sum4_acc(vu0_square(*(vu0_q *)at), ones, acc))); }
}

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(Quad unit, f32 sine) {
    vu0_q axis = unit.q;
    vu0_q r, sum, scale, w;
    vu0_q saved[2];
    s32 acc, q, bits;

    unit.q = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    sum = vu0_sum4_acc(vu0_mul(axis, axis), vu0_ones(), acc);
    scale = vu0_move_x(sine);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(axis));
    } else {
        r = vu0_zero_r();
    }
    return vu0_set_w(r, vu0_w_float(vec_w_r(unit.q)));
}

static __inline__ Quad quad(vu0_q v) { Quad q; q.q = v; return q; }
static __inline__ void set(Quad *to, Quad v) { *to = v; }
/* The product of two quaternions. */
static __inline__ vu0_q product(const Quad *a, const Quad *b) {
    vu0_q out;

    func_00453CB8(&out, a, b);
    return out;
}

/* Adds a spin to a turn, at most 0.75 degrees a step and 1.5 degrees in all. */
void func_0043FCA8(s32 unused, Quad *turn, Quad *spin) {
    Quad v = *spin;
    Quad now; vu0_q copy;
    f32 half = length4(v) * 0.5f;
    f32 step = func_00454158(0.015707964f);
    f32 most = func_00454158(0.031415928f);

    if (step < half) {
        half = step;
    }
    {
        Quad part, old;
        part.q = quat_of_sine(v, half);
        old = *turn;
        now.q = product(&old, &part);
    }
    copy = now.q; *turn = now;
    if (most < length4(now)) {
        turn->q = quat_of_sine(*turn, most);
    }
}
