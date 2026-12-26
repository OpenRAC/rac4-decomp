/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "pal/resident_big_integer.h"
#include "names/pal/game.h"

extern s32 bigint_grow_discard(s32, ResidentBigInt *);
extern s32 bigint_leading_zero_bits(ResidentBigInt *, s32 *);
extern s32 bigint_shift_bits_left(s32, ResidentBigInt *);
extern s32 bigint_shift_words_right(s32, ResidentBigInt *);
extern s32 bigint_sub_in_place(ResidentBigInt *, ResidentBigInt *);
extern s32 bigint_add_word(u64, void *);
extern s32 bigint_shift_in_word(s64, ResidentBigInt *);
extern s32 bigint_shift_words_left(s32, ResidentBigInt *);
extern s32 bigint_estimate_quotient_digit(ResidentBigInt *, ResidentBigInt *, ResidentBigInt *, ResidentBigInt *);
extern s32 bigint_sub_word(s32, ResidentBigInt *);
extern s32 bigint_shift_bits_right(s32, ResidentBigInt *);

/* Divides one big number by another with 64-bit digits, storing quotient and remainder; both
   inputs are shifted to normalize and shifted back. Returns 0 or an error code. */
s32 func_00410FF0__pal(ResidentBigInt *dividend, ResidentBigInt *divisor, ResidentBigInt *quotient, ResidentBigInt *remainder)
{
    ResidentBigInt t0;
    ResidentBigInt t1;
    s32 shift;
    s32 na;
    s32 nb;
    s32 i;
    s32 error;

    bigint_init(&t0.capacity);
    bigint_init(&t1.capacity);
    do {
        if (quotient->capacity <= 0 && (error = bigint_grow_discard(2, quotient)) != 0)
            break;
        quotient->digits[0] = 0;
        quotient->count = 1;
        if (bigint_compare(dividend, divisor) < 0) {
            error = bigint_copy(dividend, remainder);
            break;
        }
        if ((error = bigint_leading_zero_bits(divisor, &shift)) != 0)
            break;
        if (shift == 64) {
            error = 0x106;
            break;
        }
        if (shift > 0) {
            if ((error = bigint_shift_bits_left(shift, divisor)) != 0)
                break;
            if ((error = bigint_shift_bits_left(shift, dividend)) != 0)
                break;
        }
        na = dividend->count;
        nb = divisor->count;
        if ((error = bigint_copy(dividend, remainder)) != 0)
            break;
        if (nb < na) {
            if ((error = bigint_shift_words_right(na - nb, remainder)) != 0)
                break;
        } else {
            quotient->digits[0] = 1;
            quotient->count = 1;
            if ((error = bigint_sub_in_place(divisor, remainder)) != 0)
                break;
        }
        if ((error = bigint_grow_discard(na, &t1)) != 0)
            break;
        if ((error = bigint_grow_discard(2, &t0)) != 0)
            break;
        for (i = na - nb - 1; i >= 0; i--) {
            if (bigint_compare(remainder, divisor) >= 0) {
                if ((error = bigint_sub_in_place(divisor, remainder)) != 0)
                    break;
                if ((error = bigint_add_word(1, quotient)) != 0)
                    break;
            }
            if ((error = bigint_shift_in_word(dividend->digits[i], remainder)) != 0)
                break;
            if ((error = bigint_shift_words_left(1, quotient)) != 0)
                break;
            if (nb < remainder->count) {
                if ((error = bigint_estimate_quotient_digit(remainder, divisor, &t0, &t1)) != 0)
                    break;
                while (bigint_compare(&t1, remainder) > 0) {
                    if ((error = bigint_sub_word(1, &t0)) != 0)
                        break;
                    if ((error = bigint_sub_in_place(divisor, &t1)) != 0)
                        break;
                }
                if (error != 0)
                    break;
                if ((error = bigint_add_word(t0.digits[0], quotient)) != 0)
                    break;
                if ((error = bigint_sub_in_place(&t1, remainder)) != 0)
                    break;
            }
        }
        if (error != 0)
            break;
        if (shift > 0) {
            bigint_shift_bits_right(shift, remainder);
            bigint_shift_bits_right(shift, dividend);
            bigint_shift_bits_right(shift, divisor);
        }
        if (bigint_compare(remainder, divisor) < 0)
            break;
        if ((error = bigint_sub_in_place(divisor, remainder)) != 0)
            break;
        error = bigint_add_word(1, quotient);
    } while (0);
    bigint_free(&t0);
    bigint_free(&t1);
    return error;
}
