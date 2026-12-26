/* cflags: @ee29-01 -O2 -G2 -Wa,-G0 */
#include "common.h"
#include "names/pal/core.h"

/* @(#)fdlibm.h 5.1 93/09/24 */
/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

typedef union {
    double value;
    struct { u32 lo; s32 hi; } words;
} DoubleWord;

/* Shift the significand in two halves and extend the square root one bit per iteration. */
double math_sqrt_double(double x)
{
    double rounded;
    s32 hi, root, highTrial, sum, exponent, shift;
    u32 lo, lowRoot, lowTrial, bottom, bit;
    u32 sign = 0x80000000u;

    do {
        DoubleWord value;
        value.value = x;
        hi = value.words.hi;
        lo = value.words.lo;
    } while (0);
    if ((hi & 0x7FF00000) == 0x7FF00000)
        return x * x + x;
    if (hi <= 0) {
        if (((hi & 0x7FFFFFFF) | lo) == 0)
            return x;
        if (hi < 0) {
            double zero = x - x;
            return zero / zero;
        }
    }
    exponent = hi >> 20;
    if (exponent == 0) {
        while (!hi) {
            exponent -= 21;
            hi |= lo >> 11;
            lo <<= 21;
        }
        for (shift = 0; !(hi & 0x100000); shift++)
            hi <<= 1;
        exponent -= shift - 1;
        /* This fdlibm expression relies on EE word-shift semantics when shift is zero. */
        hi |= lo >> (32 - shift);
        lo <<= shift;
    }
    exponent -= 1023;
    hi = (hi & 0xFFFFF) | 0x100000;
    if (exponent & 1) {
        hi += hi + ((lo & sign) >> 31);
        lo += lo;
    }
    exponent >>= 1;
    hi += hi + ((lo & sign) >> 31);
    lo += lo;
    root = lowRoot = sum = bottom = 0;
    for (bit = 0x200000; bit; bit >>= 1) {
        highTrial = sum + bit;
        if (highTrial <= hi) {
            sum = highTrial + bit;
            hi -= highTrial;
            root += bit;
        }
        hi += hi + ((lo & sign) >> 31);
        lo += lo;
    }
    for (bit = sign; bit; bit >>= 1) {
        lowTrial = bottom + bit;
        highTrial = sum;
        if (highTrial < hi || (highTrial == hi && lowTrial <= lo)) {
            bottom = lowTrial + bit;
            if ((lowTrial & sign) == sign && !(bottom & sign))
                ++sum;
            hi -= highTrial;
            if (lo < lowTrial)
                --hi;
            lo -= lowTrial;
            lowRoot += bit;
        }
        hi += hi + ((lo & sign) >> 31);
        lo += lo;
    }
    if (hi | lo) {
        rounded = 1.0 - 1.0e-300;
        if (rounded >= 1.0) {
            rounded = 1.0 + 1.0e-300;
            if (lowRoot == 0xFFFFFFFFu) {
                lowRoot = 0;
                root++;
            } else if (rounded > 1.0) {
                if (lowRoot == 0xFFFFFFFEu)
                    root++;
                lowRoot += 2;
            } else {
                lowRoot += lowRoot & 1;
            }
        }
    }
    hi = (root >> 1) + 0x3FE00000;
    lo = lowRoot >> 1;
    if (root & 1)
        lo |= sign;
    hi += (u32)exponent << 20;
    do {
        DoubleWord value;
        value.words.hi = hi;
        value.words.lo = lo;
        x = value.value;
    } while (0);
    return x;
}
