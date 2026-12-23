/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 capacity;
    s32 length;
    u64 *limbs;
} LargeInteger;

extern void func_00410468(s32 *);
extern void func_00410478(LargeInteger *);
extern s32 func_004105C0__pal(s32, LargeInteger *);
extern s32 func_0040EA70(LargeInteger *, LargeInteger *);
extern s32 func_0040EAE0(LargeInteger *, LargeInteger *);
extern s32 func_0040EB70__pal(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_0040EDE8__pal(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_00410ED0(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_00410FF0(LargeInteger *, LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_004122D0(LargeInteger *, LargeInteger *, LargeInteger *, s32 *, s32 *, LargeInteger *, LargeInteger *);

/* Compute the common divisor and coefficients using rotating remainders. */
s32 func_00411D30__pal(LargeInteger *a, LargeInteger *b, LargeInteger *x, LargeInteger *y, LargeInteger *gcd)
{
    LargeInteger r0, r1, prev, product, adjusted;
    s32 prevSign, sign;
    LargeInteger *small, *large;
    s32 ordered, phase, status;

    sign = 1;
    prevSign = 1;
    func_00410468((s32 *)&r0);
    func_00410468((s32 *)&r1);
    func_00410468((s32 *)&prev);
    func_00410468((s32 *)&product);
    func_00410468((s32 *)&adjusted);
    ordered = 0;
    do {
        if (func_0040EAE0(a, b) >= 0) {
            large = a;
            small = b;
            status = func_0040EA70(a, &r0);
            if (status) break;
            status = func_0040EA70(b, &r1);
            if (status) break;
            ordered = 1;
        } else {
            large = b;
            small = a;
            status = func_0040EA70(b, &r0);
            if (status) break;
            status = func_0040EA70(a, &r1);
            if (status) break;
            ordered = 0;
        }
        status = func_004105C0__pal(1, &prev);
        if (status) break;
        prev.length = 1;
        prev.limbs[0] = 1;
        if (x->capacity < 1) {
            status = func_004105C0__pal(1, x);
            if (status) break;
        }
        x->length = 1;
        x->limbs[0] = 0;
        if (small->limbs[small->length - 1] == 0) {
            if (large->limbs[large->length - 1] == 0) {
                status = 0x10A;
                break;
            }
            status = func_0040EA70(large, gcd);
            if (status) break;
            if (y->capacity < 1) {
                status = func_004105C0__pal(1, y);
                if (status) break;
            }
            y->length = 1;
            y->limbs[0] = 1;
            break;
        }
        status = func_00410FF0(&r0, &r1, y, gcd);
        if (status) break;
        if (gcd->limbs[gcd->length - 1] == 0) {
            y->length = 1;
            y->limbs[0] = 1;
            status = func_0040EA70(small, gcd);
            break;
        }
        do {
            status = func_004122D0(&product, &adjusted, y, &prevSign, &sign, &prev, x);
            if (status) break;
            status = func_00410FF0(&r1, gcd, y, &r0);
            if (status) break;
            phase = 1;
            if (r0.limbs[r0.length - 1] == 0) break;
            status = func_004122D0(&product, &adjusted, y, &prevSign, &sign, &prev, x);
            if (status) break;
            status = func_00410FF0(gcd, &r0, y, &r1);
            if (status) break;
            phase = 2;
            if (r1.limbs[r1.length - 1] == 0) break;
            status = func_004122D0(&product, &adjusted, y, &prevSign, &sign, &prev, x);
            if (status) break;
            status = func_00410FF0(&r0, &r1, y, gcd);
            if (status) break;
            phase = 0;
        } while (gcd->limbs[gcd->length - 1] != 0);

        if (status) break;
        switch (phase) {
        case 0:
            func_0040EA70(&r1, gcd);
            break;
        case 2:
            func_0040EA70(&r0, gcd);
            break;
        }
        status = func_00410ED0(x, large, &product);
        if (status) break;
        if (sign > 0) {
            status = func_0040EDE8__pal(&product, gcd, &adjusted);
            if (status) break;
        } else {
            status = func_0040EB70__pal(&product, gcd, &adjusted);
            if (status) break;
        }
        status = func_00410FF0(&adjusted, small, y, &product);
        if (status) break;
        if (sign > 0) {
            status = func_0040EDE8__pal(large, y, &adjusted);
            if (status) break;
            status = func_0040EA70(&adjusted, y);
        } else {
            status = func_0040EDE8__pal(small, x, &adjusted);
            if (status) break;
            status = func_0040EA70(&adjusted, x);
        }
    } while (0);

    if (!ordered && !status) {
        status = func_0040EA70(x, &product);
        if (!status) {
            status = func_0040EA70(y, x);
            if (!status)
                status = func_0040EA70(&product, y);
        }
    }
    func_00410478(&r0);
    func_00410478(&r1);
    func_00410478(&prev);
    func_00410478(&product);
    func_00410478(&adjusted);
    return status;
}
