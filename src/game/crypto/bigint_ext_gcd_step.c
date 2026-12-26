/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 bigint_mul(void *, void *, void *);
extern s32 bigint_copy(void *, void *);
extern s32 bigint_add(void *, void *, void *);
extern s32 bigint_sub_signed(void *, void *, s32 *, void *);

/* One step of the extended Euclidean coefficient update: the new coefficient is the previous one
 * combined with quotient * current coefficient, with the sign kept apart from the magnitude. The
 * current coefficient becomes the previous one. Returns 0 or an error. */
s32 bigint_ext_gcd_step(void *sum, void *product, void *quotient, s32 *prev_sign, s32 *sign, void *prev_coef, void *coef) {
    s32 old_sign;
    s32 err;
    s32 diff_sign;

    old_sign = *prev_sign;
    *prev_sign = *sign;
    do {
        err = bigint_mul(quotient, coef, product);
        if (err != 0) {
            break;
        }
        if (*sign != old_sign) {
            err = bigint_add(prev_coef, product, sum);
            if (err != 0) {
                break;
            }
            *sign = -*sign;
        } else {
            if (bigint_sub_signed(prev_coef, product, &diff_sign, sum) != err) {
                break;
            }
            *sign = *sign * diff_sign;
        }
        err = bigint_copy(coef, prev_coef);
        if (err == 0) {
            err = bigint_copy(sum, coef);
        }
    } while (0);
    return err;
}
