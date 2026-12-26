/* cflags: @ee29-01 -O2 -G2 -Wa,-G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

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

typedef union { f32 f; s32 i; } FloatWord;
extern const f32 logf_negative_infinity;

/* Reduce the mantissa around one and evaluate the even and odd series separately. */
f32 ieee754_logf(f32 input)
{
    s32 bits, exp, adjust, side, upper;
    f32 f, k, correction, scale, squared, fourth, even, odd, half;
    const f32 hi = 0.6931381226f;
    const f32 lo = 9.058000614e-06f;

    do {
        FloatWord word;
        word.f = input;
        bits = word.i;
    } while (0);
    exp = 0;
    if (bits < 0x00800000) {
        if ((bits & 0x7FFFFFFF) == 0)
            return logf_negative_infinity;
        if (bits < 0)
            return (input - input) / 0.0f;
        exp -= 25;
        input *= 33554432.0f;
        do {
            FloatWord word;
            word.f = input;
            bits = word.i;
        } while (0);
    }
    if (bits >= 0x7F800000)
        return input + input;
    exp += (bits >> 23) - 127;
    bits &= 0x007FFFFF;
    adjust = (bits + 0x4AFB20) & 0x800000;
    do {
        FloatWord word;
        word.i = bits | (adjust ^ 0x3F800000);
        input = word.f;
    } while (0);
    exp += adjust >> 23;
    f = input - 1.0f;
    if (((bits + 15) & 0x007FFFFF) < 16) {
        if (f == 0.0f) {
            if (exp == 0)
                return 0.0f;
            k = (f32)exp;
            return k * hi + k * lo;
        }
        correction = f * f * (0.5f - 0.3333333433f * f);
        if (!exp)
            return f - correction;
        k = (f32)exp;
        return k * hi - ((correction - k * lo) - f);
    }
    scale = f / (2.0f + f);
    k = (f32)exp;
    squared = scale * scale;
    side = bits - 0x30A3D0;
    fourth = squared * squared;
    upper = 0x35C288 - bits;
    even = fourth * (0.400000006f + fourth * (0.2222219855f + fourth * 0.1531383842f));
    odd = squared * (0.6666666865f + fourth * (0.2857142985f + fourth * (0.1818357259f + fourth * 0.1479819864f)));
    side |= upper;
    correction = odd + even;
    if (side > 0) {
        half = 0.5f * f * f;
        if (exp == 0)
            return f - (half - scale * (half + correction));
        return k * hi - ((half - (scale * (half + correction) + k * lo)) - f);
    }
    if (exp == 0)
        return f - scale * (f - correction);
    return k * hi - ((scale * (f - correction) - k * lo) - f);
}
