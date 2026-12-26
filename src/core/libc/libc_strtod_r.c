/* cflags: -fno-opt-stack */
/* Matching reconstruction; public algorithm reference: newlib/libc/stdlib/strtod.c
 * newlib 8a0efa53e44919bcf5ccb1d3353618a82afdf8bc.
 * Original notice retained below; this is not an unchanged vendor file. */
/****************************************************************
 *
 * The author of this software is David M. Gay.
 *
 * Copyright (c) 1991 by AT&T.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose without fee is hereby granted, provided that this entire notice
 * is included in all copies of any software which is or includes a copy
 * or modification of this software and in all copies of the supporting
 * documentation for such software.
 *
 * THIS SOFTWARE IS BEING PROVIDED "AS IS", WITHOUT ANY EXPRESS OR IMPLIED
 * WARRANTY.  IN PARTICULAR, NEITHER THE AUTHOR NOR AT&T MAKES ANY
 * REPRESENTATION OR WARRANTY OF ANY KIND CONCERNING THE MERCHANTABILITY
 * OF THIS SOFTWARE OR ITS FITNESS FOR ANY PARTICULAR PURPOSE.
 *
 ***************************************************************/

#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

#define P 53
#define Exp_msk1 0x100000
#define Exp_mask 0x7FF00000
#define Bndry_mask 0xFFFFF
#define Bndry_mask1 0xFFFFF
#define Big0 0x7FEFFFFF
#define Big1 0xFFFFFFFF
#define Tiny0 0
#define Tiny1 1
#define Bias 1023
#define Emin (-1022)
#define DBL_DIG 15
#define DBL_MAX_EXP 1024
#define DBL_MAX_10_EXP 308
#define Ten_pmax 22
#define Log2P 1
#define n_bigtens 5
#define ERANGE 34

typedef struct Bigint {
    struct Bigint *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint;

typedef union {
    double d;
    struct {
        u32 lo;
        u32 hi;
    } w;
} DoubleBits;

#define word0(x) ((x).w.hi)
#define word1(x) ((x).w.lo)

extern const double libc_strtod_infinity[];
extern const double libc_strtod_powers_of_ten[];
extern const double libc_strtod_big_powers[];
extern const double libc_strtod_tiny_powers[];

extern void libc_memcpy(void *, void *, s32);
extern Bigint *libc_balloc(s32 *, s32);
extern void libc_bfree(s32 *, Bigint *);
extern Bigint *libc_s2b(s32 *, const char *, s32, s32, u32);
extern Bigint *libc_i2b(s32 *, s32);
extern Bigint *libc_mult(s32 *, Bigint *, Bigint *);
extern Bigint *libc_pow5mult(s32 *, Bigint *, s32);
extern Bigint *libc_lshift(s32 *, Bigint *, s32);
extern s32 libc_mcmp(Bigint *, Bigint *);
extern Bigint *libc_mdiff(s32 *, Bigint *, Bigint *);
extern double mprec_ulp(double);
extern Bigint *mprec_d2b(s32 *, double, s32 *, s32 *);
extern double mprec_ratio(Bigint *, Bigint *);

/* Converts the decimal number at the start of a string to the nearest double. The end of the number goes to
 * *se (if given), an overflow or underflow to the error number in reent. */
double libc_strtod_r(s32 *reent, const char *s00, char **se) {
    s32 bb2, bb5, bbe, bd2, bd5, bbbits, bs2, c, dsign, e1, esign, i, j, k, nd, nd0, nf, nz, nz0, sign;
    s64 e;
    const char *s, *s0, *s1;
    double aadj, aadj1, adj;
    s64 L;
    u64 z;
    u32 y;
    DoubleBits rv, rv0;
    Bigint *bb, *bb1, *bd, *bd0, *bs, *delta;

    sign = nz0 = nz = 0;
    rv.d = 0.;
    for (s = s00;; s++) {
        switch (*s) {
        case '-':
            sign = 1;
            /* fallthrough */
        case '+':
            if (*++s) {
                goto break2;
            }
            /* fallthrough */
        case 0:
            s = s00;
            goto ret;
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            continue;
        default:
            goto break2;
        }
    }
break2:
    if (*s == '0') {
        nz0 = 1;
        while (*++s == '0') {
        }
        if (!*s) {
            goto ret;
        }
    }
    s0 = s;
    y = z = 0;
    for (nd = nf = 0; (c = *s) >= '0' && c <= '9'; nd++, s++) {
        if (nd < 9) {
            y = 10 * y + c - '0';
        } else if (nd < 16) {
            z = 10 * z + c - '0';
        }
    }
    nd0 = nd;
    if (c == '.') {
        c = *++s;
        if (!nd) {
            for (; c == '0'; c = *++s) {
                nz++;
            }
            if (c > '0' && c <= '9') {
                s0 = s;
                nf += nz;
                nz = 0;
                goto have_dig;
            }
            goto dig_done;
        }
        for (; c >= '0' && c <= '9'; c = *++s) {
        have_dig:
            nz++;
            if (c -= '0') {
                nf += nz;
                for (i = 1; i < nz; i++) {
                    if (nd++ < 9) {
                        y *= 10;
                    } else if (nd <= DBL_DIG + 1) {
                        z *= 10;
                    }
                }
                if (nd++ < 9) {
                    y = 10 * y + c;
                } else if (nd <= DBL_DIG + 1) {
                    z = 10 * z + c;
                }
                nz = 0;
            }
        }
    }
dig_done:
    e = 0;
    if (c == 'e' || c == 'E') {
        if (!nd && !nz && !nz0) {
            s = s00;
            goto ret;
        }
        s00 = s;
        esign = 0;
        switch (c = *++s) {
        case '-':
            esign = 1;
            /* fallthrough */
        case '+':
            c = *++s;
        }
        if (c >= '0' && c <= '9') {
            while (c == '0') {
                c = *++s;
            }
            if (c > '0' && c <= '9') {
                e = c - '0';
                s1 = s;
                while ((c = *++s) >= '0' && c <= '9') {
                    e = 10 * e + c - '0';
                }
                if (s - s1 > 8) {
                    /* avoid confusion from exponents so large that e might overflow */
                    e = 9999999;
                }
                if (esign) {
                    e = -e;
                }
            } else {
                e = 0;
            }
        } else {
            s = s00;
        }
    }
    if (!nd) {
        if (!nz && !nz0) {
            s = s00;
        }
        goto ret;
    }
    e1 = e -= nf;

    /* Now we have nd0 digits, starting at s0, followed by a decimal point, followed by nd - nd0 digits. The
     * number we're after is the integer represented by those digits times 10**e. */
    if (!nd0) {
        nd0 = nd;
    }
    k = nd < DBL_DIG + 1 ? nd : DBL_DIG + 1;
    rv.d = y;
    if (k > 9) {
        rv.d = libc_strtod_powers_of_ten[k - 9] * rv.d + z;
    }
    bd0 = 0;
    if (nd <= DBL_DIG) {
        if (!e) {
            goto ret;
        }
        if (e > 0) {
            if (e <= Ten_pmax) {
                rv.d *= libc_strtod_powers_of_ten[e];
                goto ret;
            }
            i = DBL_DIG - nd;
            if (e <= Ten_pmax + i) {
                /* A fancier test would sometimes let us do this for larger i values. */
                e -= i;
                rv.d *= libc_strtod_powers_of_ten[i];
                rv.d *= libc_strtod_powers_of_ten[e];
                goto ret;
            }
        } else if (e >= -Ten_pmax) {
            rv.d /= libc_strtod_powers_of_ten[-e];
            goto ret;
        }
    }
    e1 += nd - k;

    /* Get starting approximation = rv.d * 10**e1 */
    if (e1 > 0) {
        if ((i = e1 & 15) != 0) {
            rv.d *= libc_strtod_powers_of_ten[i];
        }
        if (e1 &= ~15) {
            if (e1 > DBL_MAX_10_EXP) {
            ovfl:
                *reent = ERANGE;
                rv.d = libc_strtod_infinity[0];
                if (bd0) {
                    goto retfree;
                }
                goto ret;
            }
            if (e1 >>= 4) {
                for (j = 0; e1 > 1; j++, e1 >>= 1) {
                    if (e1 & 1) {
                        rv.d *= libc_strtod_big_powers[j];
                    }
                }
                /* The last multiplication could overflow. */
                word0(rv) -= P * Exp_msk1;
                rv.d *= libc_strtod_big_powers[j];
                if ((z = word0(rv) & Exp_mask) > Exp_msk1 * (DBL_MAX_EXP + Bias - P)) {
                    goto ovfl;
                }
                if (z > Exp_msk1 * (DBL_MAX_EXP + Bias - 1 - P)) {
                    /* set to largest number */
                    word0(rv) = Big0;
                    word1(rv) = Big1;
                } else {
                    word0(rv) += P * Exp_msk1;
                }
            }
        }
    } else if (e1 < 0) {
        e1 = -e1;
        if ((i = e1 & 15) != 0) {
            rv.d /= libc_strtod_powers_of_ten[i];
        }
        if (e1 &= ~15) {
            e1 >>= 4;
            if (e1 >= 1 << n_bigtens) {
                goto undfl;
            }
            for (j = 0; e1 > 1; j++, e1 >>= 1) {
                if (e1 & 1) {
                    rv.d *= libc_strtod_tiny_powers[j];
                }
            }
            /* The last multiplication could underflow. */
            rv0.d = rv.d;
            rv.d *= libc_strtod_tiny_powers[j];
            if (!rv.d) {
                rv.d = 2. * rv0.d;
                rv.d *= libc_strtod_tiny_powers[j];
                if (!rv.d) {
                undfl:
                    rv.d = 0.;
                    *reent = ERANGE;
                    if (bd0) {
                        goto retfree;
                    }
                    goto ret;
                }
                word0(rv) = Tiny0;
                word1(rv) = Tiny1;
                /* The refinement below will clean this approximation up. */
            }
        }
    }

    /* Now the hard part: adjusting rv to the correct value. Put digits into bd: true value = bd * 10^e */
    bd0 = libc_s2b(reent, s0, nd0, nd, y);

    for (;;) {
        bd = libc_balloc(reent, bd0->k);
        libc_memcpy(&bd->sign, &bd0->sign, bd0->wds * sizeof(s32) + 2 * sizeof(s32));
        bb = mprec_d2b(reent, rv.d, &bbe, &bbbits); /* rv.d = bb * 2^bbe */
        bs = libc_i2b(reent, 1);

        if (e >= 0) {
            bb2 = bb5 = 0;
            bd2 = bd5 = e;
        } else {
            bb2 = bb5 = -e;
            bd2 = bd5 = 0;
        }
        if (bbe >= 0) {
            bb2 += bbe;
        } else {
            bd2 -= bbe;
        }
        bs2 = bb2;
        i = bbe + bbbits - 1; /* logb(rv.d) */
        if (i < Emin) {       /* denormal */
            j = bbe + (P - Emin);
        } else {
            j = P + 1 - bbbits;
        }
        bb2 += j;
        bd2 += j;
        i = bb2 < bd2 ? bb2 : bd2;
        if (i > bs2) {
            i = bs2;
        }
        if (i > 0) {
            bb2 -= i;
            bd2 -= i;
            bs2 -= i;
        }
        if (bb5 > 0) {
            bs = libc_pow5mult(reent, bs, bb5);
            bb1 = libc_mult(reent, bs, bb);
            libc_bfree(reent, bb);
            bb = bb1;
        }
        if (bb2 > 0) {
            bb = libc_lshift(reent, bb, bb2);
        }
        if (bd5 > 0) {
            bd = libc_pow5mult(reent, bd, bd5);
        }
        if (bd2 > 0) {
            bd = libc_lshift(reent, bd, bd2);
        }
        if (bs2 > 0) {
            bs = libc_lshift(reent, bs, bs2);
        }
        delta = libc_mdiff(reent, bb, bd);
        dsign = delta->sign;
        delta->sign = 0;
        i = libc_mcmp(delta, bs);
        if (i < 0) {
            /* Error is less than half an ulp: check for special case of mantissa a power of two. */
            if (dsign || word1(rv) || word0(rv) & Bndry_mask) {
                break;
            }
            delta = libc_lshift(reent, delta, Log2P);
            if (libc_mcmp(delta, bs) > 0) {
                goto drop_down;
            }
            break;
        }
        if (i == 0) {
            /* exactly half-way between */
            if (dsign) {
                if ((word0(rv) & Bndry_mask1) == Bndry_mask1 && word1(rv) == 0xFFFFFFFF) {
                    /* boundary case: increment exponent */
                    word0(rv) = (word0(rv) & Exp_mask) + Exp_msk1;
                    word1(rv) = 0;
                    break;
                }
            } else if (!(word0(rv) & Bndry_mask) && !word1(rv)) {
            drop_down:
                /* boundary case: decrement exponent */
                L = (word0(rv) & Exp_mask) - Exp_msk1;
                word0(rv) = L | Bndry_mask1;
                word1(rv) = 0xFFFFFFFF;
                break;
            }
            if (!(word1(rv) & 1)) {
                break;
            }
            if (dsign) {
                rv.d += mprec_ulp(rv.d);
            } else {
                rv.d -= mprec_ulp(rv.d);
                if (!rv.d) {
                    goto undfl;
                }
            }
            break;
        }
        if ((aadj = mprec_ratio(delta, bs)) <= 2.) {
            if (dsign) {
                aadj = aadj1 = 1.;
            } else if (word1(rv) || word0(rv) & Bndry_mask) {
                if (word1(rv) == Tiny1 && !word0(rv)) {
                    goto undfl;
                }
                aadj = 1.;
                aadj1 = -1.;
            } else {
                /* special case: power of FLT_RADIX to be rounded down... */
                if (aadj < 1.) {
                    aadj = 0.5;
                } else {
                    aadj *= 0.5;
                }
                aadj1 = -aadj;
            }
        } else {
            aadj *= 0.5;
            aadj1 = dsign ? aadj : -aadj;
        }
        y = word0(rv) & Exp_mask;

        /* Check for overflow */
        if (y == Exp_msk1 * (DBL_MAX_EXP + Bias - 1)) {
            rv0.d = rv.d;
            word0(rv) -= P * Exp_msk1;
            adj = aadj1 * mprec_ulp(rv.d);
            rv.d += adj;
            if ((word0(rv) & Exp_mask) >= Exp_msk1 * (DBL_MAX_EXP + Bias - P)) {
                if (word0(rv0) == Big0 && word1(rv0) == Big1) {
                    goto ovfl;
                }
                word0(rv) = Big0;
                word1(rv) = Big1;
                goto cont;
            } else {
                word0(rv) += P * Exp_msk1;
            }
        } else {
            /* Compute adj so that the IEEE rounding rules will correctly round rv.d + adj in some half-way
             * cases. If rv.d * ulp(rv.d) is denormalized (i.e., y <= (P - 1) * Exp_msk1), we must adjust aadj to
             * avoid trouble from bits lost to denormalization; example: 1.2e-307. */
            if (y <= (P - 1) * Exp_msk1 && aadj >= 1.) {
                aadj1 = (double)(s32)(aadj + 0.5);
                if (!dsign) {
                    aadj1 = -aadj1;
                }
            }
            adj = aadj1 * mprec_ulp(rv.d);
            rv.d += adj;
        }
        z = word0(rv) & Exp_mask;
        if (y == z) {
            /* Can we stop now? */
            L = aadj;
            aadj -= L;
            /* The tolerances below are conservative. */
            if (dsign || word1(rv) || word0(rv) & Bndry_mask) {
                if (aadj < .4999999 || aadj > .5000001) {
                    break;
                }
            } else if (aadj < .4999999 / 2) {
                break;
            }
        }
    cont:
        libc_bfree(reent, bb);
        libc_bfree(reent, bd);
        libc_bfree(reent, bs);
        libc_bfree(reent, delta);
    }
retfree:
    libc_bfree(reent, bb);
    libc_bfree(reent, bd);
    libc_bfree(reent, bs);
    libc_bfree(reent, bd0);
    libc_bfree(reent, delta);
ret:
    if (se) {
        *se = (char *)s;
    }
    return sign ? -rv.d : rv.d;
}
