#ifndef VU0_ACC_H
#define VU0_ACC_H

/*
 * Turns and cross products whose ACC steps stay though nobody reads the result. On the disc the last step (vmaddw,
 * vopmsub) and the store are gone, the steps that write ACC are left, and loads, address moves and stores of other
 * statements stand between them: ACC was a register that the original's compiler took to be live to the end.
 *
 * vu0_acc is a register variable for ACC ("accum", constraint "a", is GCC's name for the FPU's accumulator, which
 * this code never uses). It is global, so flow keeps every write of it, and the dead last step goes as on the disc. The
 * other forms fail: with a local "=l" variable flow deletes all steps; an asm without an output is volatile and stops the
 * scheduler; an output in memory costs a slot of the frame or a static word. No instruction names vu0_acc.
 *
 * Opt-in: only for a file with such dead steps, included instead of vu0.h, before any function: GCC takes no global
 * register variable behind a function definition.
 */
#include "common.h"

register s32 vu0_acc __asm__("accum"); /* FAKEMATCH: keeps the dead ACC steps of the disc, see above */

#include "vu0.h"

/* vu0_cross_held(a, b): the cross product a x b, the w of a. */
static __inline__ vu0_q vu0_cross_held(vu0_q a, vu0_q b) {
    vu0_q r = a;

    __asm__("vopmula.xyz ACC, %1, %2" : "=a"(vu0_acc) : "j"(a), "j"(b));
    __asm__("vopmsub.xyz %0, %2, %3" : "+j"(r) : "a"(vu0_acc), "j"(b), "j"(a));
    return r;
}

/* vu0_sum_xyz_held(v, weight): vu0_sum_acc, for a sum in a block with such a cross product or turn. */
static __inline__ vu0_q vu0_sum_xyz_held(vu0_q v, vu0_q weight) {
    vu0_q sum;

    __asm__("vadday.x ACC, %1, %1y" : "=a"(vu0_acc) : "j"(v));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "a"(vu0_acc));
    return sum;
}

/* vu0_sum_xyz_over(v, weight): the same with the sum in the register of the weight, as vu0_sum_xyz has it. Where the ones are used
 * again further down, their copy (vmove) stands in front of vadday (func_L01_004E0060); with vu0_sum_xyz_held behind it. */
static __inline__ vu0_q vu0_sum_xyz_over(vu0_q v, vu0_q weight) {
    __asm__("vadday.x ACC, %1, %1y" : "=a"(vu0_acc) : "j"(v));
    __asm__("vmaddz.x %0, %0, %2z" : "+j"(weight) : "a"(vu0_acc), "j"(v));
    return weight;
}

/* vu0_turn_held(v, m): vu0_turn, v by the three rows of m. A macro: v and the rows are loaded where the steps need them. */
#define vu0_turn_held(v, m)                                                                                  \
    __extension__({                                                                                          \
        vu0_q v_ = (v), r_;                                                                                  \
        const vu0_q *m_ = (m);                                                                               \
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=a"(vu0_acc) : "j"(m_[0]), "j"(v_));                           \
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=a"(vu0_acc) : "0"(vu0_acc), "j"(m_[1]), "j"(v_));            \
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=a"(vu0_acc) : "0"(vu0_acc), "j"(m_[2]), "j"(v_));            \
        __asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r_) : "a"(vu0_acc), "j"(v_));                            \
        r_;                                                                                                  \
    })

#endif /* VU0_ACC_H */
