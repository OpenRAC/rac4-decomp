/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/pal/core.h"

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

/* Exact existing fdlibm.h IEEE representation fragments, recovered without
 * its unavailable transitive math.h/machine includes. */
typedef u32 __uint32_t;

typedef union
{
  double value;
  struct
  {
    __uint32_t lsw;
    __uint32_t msw;
  } parts;
} ieee_double_shape_type;

#define EXTRACT_WORDS(ix0,ix1,d)				\
do {								\
  ieee_double_shape_type ew_u;					\
  ew_u.value = (d);						\
  (ix0) = ew_u.parts.msw;					\
  (ix1) = ew_u.parts.lsw;					\
} while (0)

#define GET_HIGH_WORD(i,d)					\
do {								\
  ieee_double_shape_type gh_u;					\
  gh_u.value = (d);						\
  (i) = gh_u.parts.msw;						\
} while (0)

#define SET_HIGH_WORD(d,v)					\
do {								\
  ieee_double_shape_type sh_u;					\
  sh_u.value = (d);						\
  sh_u.parts.msw = (v);						\
  (d) = sh_u.value;						\
} while (0)

/* Actual native-only full-double log ABI; no helper implementation here. */
f64 libm_log(f64 value);
extern f64 D_00192188[];

static const f64 two54 = 1.80143985094819840000e+16;
static const f64 ivln10 = 4.34294481903251816668e-01;
static const f64 log10_2hi = 3.01029995663611771306e-01;
static const f64 log10_2lo = 3.69423907715893078616e-13;

f64 libm_log10(f64 x)
{
    s32 high;
    u32 low;
    s32 exponent;
    u32 sign;
    f64 y;
    f64 logarithm;

    EXTRACT_WORDS(high, low, x);
    exponent = 0;
    if (high < 0x00100000) {
        if (((high & 0x7FFFFFFF) | low) == 0) {
            return D_00192188[0];
        }
        if (high < 0) {
            return 0.0;
        }
        exponent -= 54;
        x *= two54;
        GET_HIGH_WORD(high, x);
    }
    if (high >= 0x7FF00000) {
        return x + x;
    }
    exponent += (high >> 20) - 1023;
    sign = ((u32)exponent & 0x80000000) >> 31;
    high = (high & 0x000FFFFF) | ((0x3FF - sign) << 20);
    y = (f64)(s32)(exponent + sign);
    SET_HIGH_WORD(x, high);
    logarithm = y * log10_2lo + ivln10 * libm_log(x);
    return logarithm + y * log10_2hi;
}
