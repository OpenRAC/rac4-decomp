/* Not matching yet: SIZE ours 300 / disc 296 (tools/try_func.py func_0045C3A0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

/*
 * vu0_quat_rows(rows, q, state, acc): the matrix of the quaternion q by the
 * VU0 program at 0xD28, stored to rows and left in vf27, vf28 and vf29.
 * vu0_quat_turn_row(v, state, acc): v turned by the three rows while they
 * are still in those registers.
 * vu0_turn_acc(v, m, acc): vu0_turn with the caller's ACC variable.
 */
#define vu0_quat_rows(rows, q, state, acc)                                                         \
    {                                                                                              \
        s32 in_;                                                                                   \
        __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15");                             \
        __asm__("vcallms 0xD28\n\tvnop"                                                            \
                : "=h"(state), "=l"(acc) : "0"(in_) : "vf27", "vf28", "vf29");                     \
        __asm__("sqc2 $vf27, %0" : "=m"((rows)[0]) : "h"(state) : "memory");                       \
        __asm__("sqc2 $vf28, %0" : "=m"((rows)[1]) : "h"(state) : "memory");                       \
        __asm__("sqc2 $vf29, %0" : "=m"((rows)[2]) : "h"(state) : "memory");                       \
    }

#define vu0_quat_turn_row(v, state, acc)                                                           \
    __extension__({                                                                                \
        vu0_q r_, v_ = (v);                                                                        \
        __asm__("vmulax.xyzw ACC, $vf27, %1x" : "=l"(acc) : "j"(v_), "h"(state));                  \
        __asm__("vmadday.xyzw ACC, $vf28, %2y" : "=l"(acc) : "0"(acc), "j"(v_), "h"(state));       \
        __asm__("vmaddz.xyzw %0, $vf29, %2z" : "=&j"(r_) : "l"(acc), "j"(v_), "h"(state));         \
        r_;                                                                                        \
    })

#define vu0_turn_acc(v, m, acc)                                                                    \
    __extension__({                                                                                \
        vu0_q r_, v_ = (v);                                                                        \
        const vu0_q *m_ = (m);                                                                     \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m_[0]), "j"(v_));                     \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m_[1]), "j"(v_));          \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m_[2]), "j"(v_));          \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "l"(acc), "j"(v_));                      \
        r_;                                                                                        \
    })

extern vu0_q D_00229BE0[3];
f32 D_0021ED3C = 0.0f;

/* v scaled to a length over all four lanes; a zero vector stays zero. */
static __inline__ vu0_q resize_xyzw(vu0_q v, f32 length) {
    vu0_q saved[2];
    vu0_q out, product, weight, sum, scale;
    s32 bits, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddaz.x ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(weight), "j"(product));
    __asm__("vmaddw.x %0, %0, %1w" : "+j"(weight) : "j"(product), "l"(acc));
    sum = weight;
    scale = vu0_move_x(length);
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    saved[0] = sum;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    out = 0;
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyzw %0, %2, Q" : "=j"(out), "=h"(q) : "j"(v), "h"(q));
    }
    return out;
}

/* Turns the shared matrix about its first row by the stick's share of the turn rate. */
void func_0045C3A0(f32 *stick) {
    vu0_q rows[3];
    vu0_q spin, w, x, y, z;
    vu0_q *m;
    f32 angle;
    s32 state, acc;

    angle = *stick * (D_0021ED3C * 0.017453292f * 0.016666668f);
    w = vu0_w_float(sqrt_asm(1.0f - angle * angle));
    spin = resize_xyzw(D_00229BE0[0], angle);
    spin = vu0_set_w(spin, vu0_upper((u64)vec_w_word(w) << 32));
    m = D_00229BE0;
    x = m[0];
    y = m[1];
    z = m[2];
    vu0_quat_rows(rows, spin, state, acc);
    m[0] = vu0_quat_turn_row(x, state, acc);
    m[1] = vu0_quat_turn_row(y, state, acc);
    m[2] = vu0_quat_turn_row(z, state, acc);
}
