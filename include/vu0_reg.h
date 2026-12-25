#ifndef VU0_REG_H
#define VU0_REG_H

#include "vu0.h"

/*
 * Normalize, resize and the quaternion of an angle for code with integer
 * multiplies between the steps of ACC, Q and $vf15.
 *
 * GCC knows none of these three registers, so every helper needs a variable
 * that stands for them and keeps the steps in order. vu0.h puts it in LO
 * (ACC) or HI (Q, $vf15). A mult or madd writes both, so with one of them
 * between two steps GCC saves the stand-in (mfhi, mthi) or keeps the steps
 * together. On the disc func_L01_00441AB0 has madd between vadday and vmaddz,
 * madd between vrsqrt and vwaitq, and mult between qmtc2 and vcallms, with no
 * mfhi and no other register used up.
 *
 * FAKEMATCH: here the stand-in is a register that holds a constant and that
 * GCC never gives out: $0, as in vu0_sqrt_r and vu0_normalize_r of
 * vu0_fixed.h, and $vf0 for ACC where Q has $0. No instruction writes them;
 * they are only the scheduler's names for ACC, Q and $vf15.
 *
 * Places on the disc (func_L01_00441AB0):
 *   madd between vadday and vmaddz    4430B0 to 4430BC
 *   madd between vrsqrt and vwaitq    4430E0 to 443164
 *   mult between qmtc2 and vcallms    44319C to 4431A4
 * No other listing of the level programs has a multiply between the steps of
 * a sum or behind a vrsqrt, so vu0.h's LO and HI are not wrong elsewhere:
 * use these helpers only where integer code stands between the steps.
 *
 * What else was tried for the first normalize of func_L01_00441AB0 (7240
 * bytes, SN 2.95.3, 2026-12-25), with everything else as on the disc:
 *   these helpers                               0
 *   Q in HI (vu0_normalize, _slot, _over)       8 bytes long (mfhi, mthi)
 *   vrsqrt without an output, or with a clobber
 *     only                                      volatile: nothing passes it
 *   Q in an FPR                                 the length of the next quad
 *                                               in f5, on the disc in f4
 *   Q in "accum" (vu0_acc.h)                    does not compile: every mult
 *                                               writes that register
 *   ACC and Q both in $0                        vadday one place early
 *   ACC through the product                     vf1 and vf2 exchanged
 *
 * The helpers, and which register of the disc's code each one is for:
 *   vu0_ones_reg()               the ones of all of them
 *   vu0_normalize_reg(unit)      madd between the steps of ACC and Q
 *   vu0_axis_quat_reg(axis,      mult between the qmtc2 to $vf15 and the
 *     half, zero)                call of the microprogram 0xC60
 *   vu0_resize_at_reg(v,         the first resize behind that call: its Q
 *     length, acc)               decides the order of mult and qmtc2
 *   vu0_resize_own_word(p,       no fixed register; it is here because it
 *     length)                    shares the ones and the word of a length
 * vu0_normalize_by(unit, vu0_ones_reg()) of vu0.h serves the normalizes that
 * have no integer code beside them.
 *
 * func_L01_00441AB0.
 */

/*
 * vu0_ones_reg(): vu0_ones, used by all helpers of this header.
 *
 * The LINE of the macro counts, and so does the name of this file: gcse
 * hashes an asm by its text, file and line, modulo its table size, and the
 * spill slots of the values it shares follow that order. In
 * func_L01_00441AB0 (955 entries) the ones go between the counter + 1 (173)
 * and the counter & 1 (181), which is what lines 69 to 75 give; vu0.h's own
 * line gives 887 there. Keep the macro on one of these lines.
 */
static __inline__ vu0_q vu0_ones_reg(void) {
    return vu0_ones_here();
}

/* vu0_normalize_reg(unit): vu0_normalize with ACC in $vf0 and Q in $0. */
static __inline__ void vu0_normalize_reg(vu0_q *unit) {
    register vu0_q acc __asm__("vf0"); /* FAKEMATCH: see above. */
    register s32 q __asm__("$0");      /* FAKEMATCH: see above. */
    vu0_q saved[2], squares, ones, sum;
    s32 bits;

    squares = vu0_mul(*unit, *unit);
    ones = vu0_ones_reg();
    __asm__("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(squares));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(ones), "j"(squares), "j"(acc));
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=r"(q) : "j"(sum));
    bits = vu0_low_word(sum);
    if (bits) {
        vu0_q r;

        __asm__("vwaitq" : : );
        r = *unit;
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=r"(q) : "1"(q));
        *unit = r;
    } else {
        vu0_q zero;

        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
        *unit = saved[1] = zero;
    }
}

/*
 * vu0_axis_quat_reg(axis, half, zero): vu0_axis_quat with $vf15 in $0 and the
 * caller's zero vector. In $0 the qmtc2 has one dependent more (the vrsqrt of
 * the resize behind it) than the mult beside it, and goes in front of it.
 */
static __inline__ vu0_q vu0_axis_quat_reg(vu0_q axis, f32 half, vu0_q zero) {
    register s32 vf15 __asm__("$0"); /* FAKEMATCH: see above. */
    vu0_q word, quat, lanes;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(half));
    __asm__("qmtc2.ni %1, $vf15" : "=r"(vf15) : "r"(word) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes) : "r"(vf15) : "vf15", "lo");
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(quat) : "j"(axis), "j"(lanes));
    return vu0_sub_y_w(quat, zero, lanes);
}

/* vu0_resize_at_reg(v, length, acc): vu0_resize_at_acc with Q in $0. */
static __inline__ vu0_q vu0_resize_at_reg(const vu0_q *v, f32 length, s32 *acc) {
    register s32 q __asm__("$0"); /* FAKEMATCH: see above. */
    vu0_q weight = vu0_ones_reg();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, word;

    r = *v;
    word = vu0_word(length);
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=r"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "r"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/*
 * vu0_resize_own_word(p, length): vu0_resize_own of the vector at p, its mfc1
 * by vu0_word, which gcse shares with the word of another resize to the same
 * length. ACC and Q are in LO and HI, as in vu0_resize_own.
 */
static __inline__ vu0_q vu0_resize_own_word(const vu0_q *p, f32 length) {
    vu0_q v = *p;
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones_reg();
    product = vu0_mul(v, v);
    word = vu0_word(length);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    /* One line, one nop in front of vrsqrt (@divpad). */
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "+j"(r), "=h"(q) : "1"(q));
        out = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

#endif /* VU0_REG_H */
