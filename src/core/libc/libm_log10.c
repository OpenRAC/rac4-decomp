/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

/* Base 10 logarithm, as fdlibm's e_log10.c:
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely
 * granted, provided that this notice is preserved. */

typedef union {
    f64 value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} log10_ieee_double_shape_type;

#define EXTRACT_WORDS(ix0,ix1,d)				\
do {								\
  log10_ieee_double_shape_type ew_u;					\
  ew_u.value = (d);						\
  (ix0) = ew_u.parts.msw;					\
  (ix1) = ew_u.parts.lsw;					\
} while (0)

#define GET_HIGH_WORD(i,d)					\
do {								\
  log10_ieee_double_shape_type gh_u;					\
  gh_u.value = (d);						\
  (i) = gh_u.parts.msw;						\
} while (0)

#define SET_HIGH_WORD(d,v)					\
do {								\
  log10_ieee_double_shape_type sh_u;					\
  sh_u.value = (d);						\
  sh_u.parts.msw = (v);						\
  (d) = sh_u.value;						\
} while (0)

extern f64 libm_log(f64);


/* Works out the base 10 logarithm of a number; minus infinity for zero, zero for a negative one. */
f64 libm_log10(f64 x)
{
	f64 y,z;
	s32 i,k,hx;
	u32 lx;

	EXTRACT_WORDS(hx,lx,x);

	k = 0;
	if (hx < 0x00100000) {
		if (((hx & 0x7fffffff) | lx) == 0)
			return -1.80143985094819840000e+16/0.0;	/* minus infinity */
		if (hx < 0) return 0.0;
		k -= 54;	/* a subnormal number: scale it up */
		x *= 1.80143985094819840000e+16;
		GET_HIGH_WORD(hx,x);
	}
	if (hx >= 0x7ff00000) return x + x;
	k += (hx >> 20) - 1023;
	i = ((u32)k & 0x80000000) >> 31;
	hx = (hx & 0x000fffff) | ((0x3ff - i) << 20);
	y = (f64)(k + i);
	SET_HIGH_WORD(x,hx);
	z = y * 3.69423907715893078616e-13 + 4.34294481903251816668e-01 * libm_log(x);
	return z + y * 3.01029995663611771306e-01;
}
