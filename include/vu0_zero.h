#ifndef VU0_ZERO_H
#define VU0_ZERO_H

#include "vu0.h"

/*
 * vu0_zero_kept(): a zero quadword that stays in a vector register: `qmtc2 $zero, vfN` once and the stores behind it by
 * `sqc2 vfN`. With vu0_zero_r() (vu0_fixed.h) the compiler puts $0 itself into each store. The variable is at file scope because
 * one inside a function is folded, and it is in a header of its own because it also stops the folding of vu0_zero_r() in the
 * file that has it. $0 cannot be written, so nothing is kept in a chosen register.
 * SN 2.95.3, func_0051C940 (3256 bytes), only the zero changed, differing bytes: this helper 0, vu0_zero_r() 64.
 */
register vu0_q vu0_r0 __asm__("$0"); /* FAKEMATCH: the compiler's own move of $0 stands in a branch slot, where no asm goes */
static __inline__ vu0_q vu0_zero_kept(void) {
    return vu0_r0;
}

#endif /* VU0_ZERO_H */
