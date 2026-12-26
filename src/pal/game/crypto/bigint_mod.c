/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

extern void bigint_init(s32 *);
extern void bigint_free(BigInt *);
extern s32 bigint_grow_discard(s32, BigInt *);
extern s32 bigint_compare(BigInt *, BigInt *);
extern s32 bigint_copy(BigInt *, BigInt *);
extern s32 bigint_leading_zero_bits(BigInt *, s32 *);
extern s32 bigint_shift_bits_left(s32, BigInt *);
extern s32 bigint_shift_words_right(s32, BigInt *);
extern s32 bigint_sub_in_place(BigInt *, BigInt *);
extern s32 bigint_shift_in_word(s64, BigInt *);
extern s32 bigint_estimate_quotient_digit(BigInt *, BigInt *, BigInt *, BigInt *);
extern s32 bigint_shift_bits_right(s32, BigInt *);

/* Reduces a big number by a modulus using 64-bit digits and stores the remainder. Returns 0 or
   an error code. */
s32 func_00411388__pal(BigInt *value, BigInt *modulus, BigInt *remainder)
{
    BigInt t0;
    BigInt t1;
    s32 shift;
    s32 na;
    s32 nb;
    s32 i;
    s32 error;

    bigint_init(&t0.capacity);
    bigint_init(&t1.capacity);
    for (;;) {
        if (bigint_compare(value, modulus) < 0) {
            error = bigint_copy(value, remainder);
            break;
        }
        if ((error = bigint_leading_zero_bits(modulus, &shift)) != 0)
            break;
        if (shift == 64) {
            error = 0x107;
            break;
        }
        if (shift > 0) {
            if ((error = bigint_shift_bits_left(shift, modulus)) != 0)
                break;
            if ((error = bigint_shift_bits_left(shift, value)) != 0)
                break;
        }
        na = value->count;
        nb = modulus->count;
        if ((error = bigint_copy(value, remainder)) != 0)
            break;
        if (nb < na) {
            if ((error = bigint_shift_words_right(na - nb, remainder)) != 0)
                break;
        } else {
            if ((error = bigint_sub_in_place(modulus, remainder)) != 0)
                break;
        }
        if ((error = bigint_grow_discard(na, &t1)) != 0)
            break;
        if ((error = bigint_grow_discard(2, &t0)) != 0)
            break;
        for (i = na - nb - 1; i >= 0; i--) {
            if (bigint_compare(remainder, modulus) >= 0) {
                if ((error = bigint_sub_in_place(modulus, remainder)) != 0)
                    break;
            }
            if ((error = bigint_shift_in_word(value->words[i], remainder)) != 0)
                break;
            if (nb < remainder->count) {
                if ((error = bigint_estimate_quotient_digit(remainder, modulus, &t0, &t1)) != 0)
                    break;
                while (bigint_compare(&t1, remainder) > 0) {
                    if ((error = bigint_sub_in_place(modulus, &t1)) != 0)
                        break;
                }
                if (error != 0)
                    break;
                if ((error = bigint_sub_in_place(&t1, remainder)) != 0)
                    break;
            }
        }
        if (error != 0)
            break;
        if (shift > 0) {
            bigint_shift_bits_right(shift, remainder);
            bigint_shift_bits_right(shift, value);
            bigint_shift_bits_right(shift, modulus);
        }
        if (bigint_compare(remainder, modulus) >= 0)
            error = bigint_sub_in_place(modulus, remainder);
        break;
    }
    bigint_free(&t0);
    bigint_free(&t1);
    return error;
}
