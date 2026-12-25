#ifndef VU0_FIXED_H
#define VU0_FIXED_H

#include "vu0.h"

/*
 * The two registers that hold a constant: $0 (all bits zero) and VF0 (0, 0, 0, 1).
 * Neither can be written and the compiler never allocates either, so naming one
 * keeps no variable in a chosen register. It lets the compiler itself store or
 * move the constant: such a store has the memory unit and its latency in the
 * scheduler and may fill a delay slot, which an asm statement never does.
 * Only the helpers below name them (AGENTS.md; tools/check_repository.py).
 */

/* qzero_r(p): `sq $0, (p)` as the compiler's own store. vu0.h's qzero() is the
 * same instruction as an asm; use the one whose place in the code is the disc's. */
static __inline__ void qzero_r(void *p) {
    register vu0_q zero __asm__("$0");
    *(vu0_q *)p = zero;
}

/* vu0_zero_r(): a zero quadword as a value, `por rd, $0, $0` or `qmtc2 $0, vfN`. */
static __inline__ vu0_q vu0_zero_r(void) {
    register vu0_q zero __asm__("$0");
    return zero;
}

/* vu0_unit_r(): VF0 as a value. */
static __inline__ vu0_q vu0_unit_r(void) {
    register vu0_q unit __asm__("vf0");
    return unit;
}

/* vu0_store_unit(p): `sqc2 $vf0, (p)`, the last row of a matrix. The variable is
 * at file scope: inside the function the compiler copies it to another register. */
register vu0_q vu0_vf0 __asm__("vf0");
static __inline__ void vu0_store_unit(vu0_q *p) {
    *p = vu0_vf0;
}

/*
 * vu0_resize4(v, length): v scaled to a length over all four lanes, into a new
 * vector; the quadword 0 for a zero vector, `qmtc2 $zero` in the slot of the
 * beq. It is here and not in vu0.h because of that zero.
 *
 * US listings (each function name once, frontbin copies left out): a vrsqrt with
 * a length and vmulq.xyzw behind it, with `qmtc2 $zero` for the other arm, at 9
 * sites in 7 functions: func_0043C838, func_0043E500, func_0043F680 (2),
 * func_0043F8B8, func_0045BFA0 (2), func_0045C3A0, func_L01_003D7900.
 *
 * SN 2.95.3, func_0043C838 (852 bytes), tested 2026-12-24, the same C with only
 * the zero changed; points of the text score, 0 = exact:
 *   vu0_zero_r()     0
 *   0               15
 *   vu0_zero_q()    12
 */
static __inline__ vu0_q vu0_resize4(vu0_q v, f32 length) {
    vu0_q r, scale, sum;
    vu0_q saved[2];
    s32 acc, q, bits;

    scale = vu0_move_x(length);
    sum = vu0_sum4_acc(vu0_mul(v, v), vu0_ones(), acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));
    } else {
        r = vu0_zero_r();
    }
    return r;
}

/*
 * vu0_resize4_sum(v, length, sum): vu0_resize4 given the sum of the squares, for a caller that makes the sum before it does
 * something else: the unit axis of func_0045C3A0 is copied, its sum is made from the first variable, and that variable then
 * takes the w word of the quaternion.
 * US listings: the sites of vu0_resize4 (9 in 7 functions).
 * SN 2.95.3, tested 2026-12-24 in func_0045C3A0 (296 bytes), differing words: this helper 0, vu0_resize4 7.
 */
static __inline__ vu0_q vu0_resize4_sum(vu0_q v, f32 length, vu0_q sum) {
    vu0_q r, scale;
    vu0_q saved[2];
    s32 q, bits;

    scale = vu0_move_x(length);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));
    } else {
        r = vu0_zero_r();
    }
    return r;
}

/*
 * vu0_resize4_to(r, v, length, acc): vu0_resize4 as a macro on the caller's result and acc, with vu0_sum4_own for its sum. In
 * func_0043E500 (1032 bytes) vu0_resize4 is 28 bytes longer.
 */
#define vu0_resize4_to(r, v, length, acc)                                      \
    {                                                                          \
        vu0_q scale_, sum4_;                                                   \
        vu0_q saved_[2];                                                       \
        s32 bits_, q_;                                                         \
        sum4_ = vu0_sum4_own(vu0_mul(v, v), acc);                              \
        scale_ = vu0_move_x(length);                                           \
        __asm__("vrsqrt Q, %1x, %2x" : "=h"(q_) : "j"(scale_), "j"(sum4_));    \
        saved_[0] = sum4_;                                                     \
        __asm__("qmfc2.ni %0, %1" : "=r"(bits_) : "j"(sum4_));                 \
        if (bits_) {                                                           \
            __asm__("vwaitq" : : "h"(q_));                                     \
            __asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));                \
        } else {                                                               \
            r = vu0_zero_r();                                                  \
        }                                                                      \
    }

/* vu0_zero_held(): the same zero, made by an instruction that reads $0 as an
 * operand. A call clobbers $0 for the scheduler, so the `por` stays between the
 * two calls it stands between; vu0_zero_q() moves up over them, vu0_zero_r() and
 * a plain 0 are folded into the argument.
 *
 * US listings (each function name once): por rd, $0, $0 between two calls of one
 * block at 62 sites in 49 functions.
 * SN 2.95.3, tested 2026-12-24, the same C with only the zero changed, differing
 * bytes, "size" where the length differs, A func_0041D6A8, B func_L01_0046AF90:
 *                            A     B
 *   this helper              0     0
 *   vu0_zero_q()            47  size
 *   vu0_zero_r(), plain 0   59  size
 * Also func_L01_0044B930 and func_L01_004C8460. */
static __inline__ vu0_q vu0_zero_held(void) {
    register vu0_q zero __asm__("$0");
    vu0_q r;

    __asm__("por %0, %1, %1" : "=r"(r) : "r"(zero));
    return r;
}

/* vu0_resize4_word(v, word, sum): vu0_resize4_sum given the word of the length
 * (vu0_word), for a caller that reads it in front of the sum and the root of the
 * w: qmtc2 alone is left here. The word is then in the register of a 32-bit
 * variable of the caller, not in the one that vu0_move_x takes.
 *
 * US listings: one of the 9 sites of vu0_resize4, func_L01_003D7900.
 * SN 2.95.3, tested in func_L01_003D7900 (2280 bytes), differing
 * words: this helper 0, vu0_resize4_sum 6, vu0_resize4 52. */
static __inline__ vu0_q vu0_resize4_word(vu0_q v, s32 word, vu0_q sum) {
    vu0_q r, scale;
    vu0_q saved[2];
    s32 q, bits;

    scale = vu0_word_x(word);
    vu0_rsqrt_by(scale, sum, q);
    saved[0] = sum;
    bits = vu0_low_word(sum);
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));
    } else {
        r = vu0_zero_r();
    }
    return r;
}

/* vu0_unit4(v, sum): v scaled to length 1 over all four lanes, given the sum of
 * its squares, without a test for a zero vector: vrsqrt, vwaitq, vmulq.xyzw in
 * one asm. For the unit quaternion of a turn; vu0_resize4 is the form with a
 * length and a test.
 *
 * US listings (each function name once): func_L01_00406718, func_L01_004731D0
 * and func_0043F8B8, one site each. */
static __inline__ vu0_q vu0_unit4(vu0_q v, vu0_q sum) {
    __asm__("vrsqrt Q, $vf0w, %1x\n\tvwaitq\n\tvmulq.xyzw %0, %0, Q" : "+j"(v) : "j"(sum));
    return v;
}

#endif /* VU0_FIXED_H */
