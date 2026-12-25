/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s64 func_0012FE48(s64, s64);
extern s64 func_0012FEB0(s64, s64);
extern s64 func_00130480(s64, s64);

/* Computes the inverse used for the Montgomery constant of the odd word argument with the
   extended Euclidean algorithm. Returns 0 when there is none. */
s64 word_mod_inverse(s64 modulus) {
    s64 quotient;
    s64 next_coeff;
    s64 remainder;
    s64 divisor;
    s64 dividend;
    s64 prev_coeff;
    s64 coeff;
    s32 sign;

    prev_coeff = 0;
    dividend = modulus;
    coeff = 1;
    sign = -1;
    divisor = func_00130480(0 - modulus, modulus);
    if (divisor != 0) {
        do {
            sign = -sign;
            quotient = func_0012FEB0(dividend, divisor);
            remainder = func_00130480(dividend, divisor);
            dividend = divisor;
            next_coeff = func_0012FE48(quotient, coeff) + prev_coeff;
            prev_coeff = coeff;
            coeff = next_coeff;
            divisor = remainder;
        } while (divisor != 0);
    }
    prev_coeff = (sign <= -1) ? (modulus - prev_coeff) : prev_coeff;
    if (dividend == 1) {
        return func_00130480(prev_coeff, modulus);
    }
    return 0;
}
