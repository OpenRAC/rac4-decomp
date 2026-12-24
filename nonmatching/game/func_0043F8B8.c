/* Not matching yet: BYTES 10/268 (tools/try_func.py func_0043F8B8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

/* The register $zero as a quadword. */
register vu0_q zero_quad __asm__("$0");

#define ones_here() __extension__({ vu0_q w_; __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(w_)); w_; })

/* The sum of the four lanes of v in the x lane of weight. */
#define sum_xyzw(v, weight, acc)                                             \
    __extension__({                                                          \
        vu0_q v_ = (v), r_ = (weight);                                       \
        __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_));              \
        __asm__("vmaddaz.x ACC, %1, %2z" : "=l"(acc) : "j"(r_), "j"(v_), "0"(acc)); \
        __asm__("vmaddw.x %0, %0, %1w" : "+j"(r_) : "j"(v_), "l"(acc));      \
        r_;                                                                  \
    })

/* The quadword (0, 0, 0, w) with the w lane of v. */
static __inline__ vu0_q w_only(vu0_q v) {
    vu0_q upper;
    s32 w;
    s32 x;
    u64 zw;
    __asm__("pcpyud %1, %3, %3\n\tprot3w %0, %1\n\tmove %2, %0" : "=&r"(w), "=&r"(upper), "=r"(x) : "r"(v));
    __asm__("dsll32 %0, %1, 0" : "=&r"(zw) : "r"(x));
    return vu0_upper(zw);
}

/* Keeps of the turn q only the part around the axis; its w comes from the unit length. */
void func_0043F8B8(s32 unused, vu0_q *q, const vu0_q *axis) {
    vu0_q saved[2];
    vu0_q zero = vu0_clear();
    vu0_q lanes, scale, weight, turn, unit, out, sum, root;
    f32 dot;
    s32 bits, state, vf15, acc;

    turn = *axis;
    lanes = vu0_from_quad(vu0_call_c60(0.0f, vf15));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(turn) : "j"(lanes));
    __asm__("vsuby.w %0, %1, %2y" : "+j"(turn) : "j"(zero), "j"(lanes));
    sum = sum_xyzw(vu0_mul(turn, turn), ones_here(), acc);
    __asm__("vrsqrt Q, $vf0w, %1x\n\tvwaitq\n\tvmulq.xyzw %0, %0, Q" : "+j"(turn) : "j"(sum));
    unit = vu0_copy(turn);
    turn = vu0_mul(turn, *q);
    dot = vec_x(sum_xyzw(turn, ones_here(), acc));
    scale = vu0_move_x(dot); sum = sum_xyzw(vu0_mul(unit, unit), ones_here(), acc);
    __asm__("vrsqrt Q, %2x, %3x\n\tqmfc2.ni %1, %3" : "=m"(saved[0]), "=r"(bits) : "j"(scale), "j"(sum));
    saved[0] = sum;
    root = vu0_w_float(sqrt_asm(1.0f - dot * dot));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyzw %0, %1, Q" : "=j"(out) : "j"(unit));
    } else {
        out = zero_quad;
    }
    *q = vu0_set_w(out, w_only(root));
}
