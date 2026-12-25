/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 bigint_compare(s32, s32);
extern s32 bigint_add(s32, s32, s32);
extern s32 bigint_sub(s32, s32, s32);
/* Subtracts b from a, each given as magnitude and sign, storing the result's magnitude and sign.
   Returns 0 or an error. */
s32 bigint_sub_with_signs(s32 a, s32 a_sign, s32 b, s32 b_sign, s32 result, s32 *result_sign) {
    if (bigint_compare(a, b) >= 0) {
        *result_sign = a_sign;
        if (a_sign == b_sign) {
            return bigint_sub(a, b, result);
        }
        return bigint_add(a, b, result);
    }
    *result_sign = -b_sign;
    if (a_sign == b_sign) {
        return bigint_sub(b, a, result);
    }
    return bigint_add(a, b, result);
}
