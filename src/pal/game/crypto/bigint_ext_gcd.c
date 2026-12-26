/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 length;
    u64 *limbs;
} LargeInteger;

extern void bigint_init(s32 *);
extern void bigint_free(LargeInteger *);
extern s32 bigint_grow_discard(s32, LargeInteger *);
extern s32 bigint_copy(LargeInteger *, LargeInteger *);
extern s32 bigint_compare(LargeInteger *, LargeInteger *);
extern s32 bigint_add(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 bigint_sub(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 bigint_mul(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 bigint_divmod(LargeInteger *, LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 bigint_ext_gcd_step(LargeInteger *, LargeInteger *, LargeInteger *, s32 *, s32 *, LargeInteger *, LargeInteger *);

/* Compute the common divisor and coefficients using rotating remainders. */
s32 func_00411D30__pal(LargeInteger *first, LargeInteger *second, LargeInteger *x, LargeInteger *y, LargeInteger *gcd)
{
    LargeInteger r0, r1, prev, product, adjusted;
    s32 prevSign, sign;
    LargeInteger *small, *large;
    s32 ordered, phase, error;

    sign = 1;
    prevSign = 1;
    bigint_init((s32 *)&r0);
    bigint_init((s32 *)&r1);
    bigint_init((s32 *)&prev);
    bigint_init((s32 *)&product);
    bigint_init((s32 *)&adjusted);
    ordered = 0;
    do {
        if (bigint_compare(first, second) >= 0) {
            large = first;
            small = second;
            error = bigint_copy(first, &r0);
            if (error) break;
            error = bigint_copy(second, &r1);
            if (error) break;
            ordered = 1;
        } else {
            large = second;
            small = first;
            error = bigint_copy(second, &r0);
            if (error) break;
            error = bigint_copy(first, &r1);
            if (error) break;
            ordered = 0;
        }
        error = bigint_grow_discard(1, &prev);
        if (error) break;
        prev.length = 1;
        prev.limbs[0] = 1;
        if (x->capacity < 1) {
            error = bigint_grow_discard(1, x);
            if (error) break;
        }
        x->length = 1;
        x->limbs[0] = 0;
        if (small->limbs[small->length - 1] == 0) {
            if (large->limbs[large->length - 1] == 0) {
                error = 0x10A;
                break;
            }
            error = bigint_copy(large, gcd);
            if (error) break;
            if (y->capacity < 1) {
                error = bigint_grow_discard(1, y);
                if (error) break;
            }
            y->length = 1;
            y->limbs[0] = 1;
            break;
        }
        error = bigint_divmod(&r0, &r1, y, gcd);
        if (error) break;
        if (gcd->limbs[gcd->length - 1] == 0) {
            y->length = 1;
            y->limbs[0] = 1;
            error = bigint_copy(small, gcd);
            break;
        }
        do {
            error = bigint_ext_gcd_step(&product, &adjusted, y, &prevSign, &sign, &prev, x);
            if (error) break;
            error = bigint_divmod(&r1, gcd, y, &r0);
            if (error) break;
            phase = 1;
            if (r0.limbs[r0.length - 1] == 0) break;
            error = bigint_ext_gcd_step(&product, &adjusted, y, &prevSign, &sign, &prev, x);
            if (error) break;
            error = bigint_divmod(gcd, &r0, y, &r1);
            if (error) break;
            phase = 2;
            if (r1.limbs[r1.length - 1] == 0) break;
            error = bigint_ext_gcd_step(&product, &adjusted, y, &prevSign, &sign, &prev, x);
            if (error) break;
            error = bigint_divmod(&r0, &r1, y, gcd);
            if (error) break;
            phase = 0;
        } while (gcd->limbs[gcd->length - 1] != 0);

        if (error) break;
        switch (phase) {
        case 0:
            bigint_copy(&r1, gcd);
            break;
        case 2:
            bigint_copy(&r0, gcd);
            break;
        }
        error = bigint_mul(x, large, &product);
        if (error) break;
        if (sign > 0) {
            error = bigint_sub(&product, gcd, &adjusted);
            if (error) break;
        } else {
            error = bigint_add(&product, gcd, &adjusted);
            if (error) break;
        }
        error = bigint_divmod(&adjusted, small, y, &product);
        if (error) break;
        if (sign > 0) {
            error = bigint_sub(large, y, &adjusted);
            if (error) break;
            error = bigint_copy(&adjusted, y);
        } else {
            error = bigint_sub(small, x, &adjusted);
            if (error) break;
            error = bigint_copy(&adjusted, x);
        }
    } while (0);

    if (!ordered && !error) {
        error = bigint_copy(x, &product);
        if (!error) {
            error = bigint_copy(y, x);
            if (!error)
                error = bigint_copy(&product, y);
        }
    }
    bigint_free(&r0);
    bigint_free(&r1);
    bigint_free(&prev);
    bigint_free(&product);
    bigint_free(&adjusted);
    return error;
}
