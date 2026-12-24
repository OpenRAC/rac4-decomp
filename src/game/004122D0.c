/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00410ED0(void *, void *, void *);
extern s32 func_0040EA70(void *, void *);
extern s32 func_0040EB70(void *, void *, void *);
extern s32 func_004123E8(void *, void *, s32 *, void *);

/* One step of the extended Euclidean coefficient update: the new coefficient is the previous one
 * combined with quotient * current coefficient, with the sign kept apart from the magnitude. The
 * current coefficient becomes the previous one. Returns 0 or an error. */
s32 func_004122D0(void *sum, void *product, void *quotient, s32 *prev_sign, s32 *sign, void *prev_coef, void *coef) {
    s32 old_sign;
    s32 err;
    s32 diff_sign;

    old_sign = *prev_sign;
    *prev_sign = *sign;
    do {
        err = func_00410ED0(quotient, coef, product);
        if (err != 0) {
            break;
        }
        if (*sign != old_sign) {
            err = func_0040EB70(prev_coef, product, sum);
            if (err != 0) {
                break;
            }
            *sign = -*sign;
        } else {
            if (func_004123E8(prev_coef, product, &diff_sign, sum) != err) {
                break;
            }
            *sign = *sign * diff_sign;
        }
        err = func_0040EA70(coef, prev_coef);
        if (err == 0) {
            err = func_0040EA70(sum, coef);
        }
    } while (0);
    return err;
}
