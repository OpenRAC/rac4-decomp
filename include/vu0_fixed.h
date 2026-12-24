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

#endif /* VU0_FIXED_H */
