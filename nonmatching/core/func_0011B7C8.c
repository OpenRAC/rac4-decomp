/* Not matching yet: BYTES 2/1556 (2 words differ) (tools/try_func.py func_0011B7C8 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
#include "common.h"

/* Natural logarithm, as fdlibm's e_log.c:
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely
 * granted, provided that this notice is preserved.
 * The do { } while (0) blocks are fdlibm's own word macros written out. */

typedef union {
    f64 value;
    struct {
        u32 lsw;
        u32 msw;
    } parts;
} log_ieee_double_shape_type;


/* Works out the natural logarithm of a number. */
f64 func_0011B7C8(f64 x) {
	f64 half_square,fraction,ratio,ratio_sq,poly,ratio_pow4,even_terms,odd_terms,exponent_value;
	s32 exponent,high_word,i,j;
	u32 low_word;

	do {
	    log_ieee_double_shape_type ew_u;
	    ew_u.value = (x);
	    (high_word) = ew_u.parts.msw;
	    (low_word) = ew_u.parts.lsw;
	} while (0);

	exponent=0;
	if (high_word < 0x00100000) {			/* x < 2**-1022  */
	    if (((high_word&0x7fffffff)|low_word)==0)
		return -1.80143985094819840000e+16/0.0;		/* log(+-0)=-inf */
	    if (high_word<0) return 0.0;	/* log(-#) = NaN */
	    exponent -= 54; x *= 1.80143985094819840000e+16; /* subnormal number, scale up x */
	    do {
		log_ieee_double_shape_type gh_u;
		gh_u.value = (x);
		(high_word) = gh_u.parts.msw;
	    } while (0);
	}
	if (high_word >= 0x7ff00000) return x+x;
	exponent += (high_word>>20)-1023;
	high_word &= 0x000fffff;
	i = (high_word+0x95f64)&0x100000;
	do {	/* normalize x or x/2 */
	    log_ieee_double_shape_type sh_u;
	    sh_u.value = (x);
	    sh_u.parts.msw = (high_word|(i^0x3ff00000));
	    (x) = sh_u.value;
	} while (0);
	exponent += (i>>20);
	fraction = x-1.0;
	if((0x000fffff&(2+high_word))<3) {	/* |f| < 2**-20 */
	    if(fraction==0.0) if(exponent==0) return 0.0;  else {exponent_value=(double)exponent;
				 return exponent_value*6.93147180369123816490e-01+exponent_value*1.90821492927058770002e-10;}
	    poly = fraction*fraction*(0.5-0.33333333333333333*fraction);
	    if(exponent==0) return fraction-poly; else {exponent_value=(double)exponent;
                     return exponent_value*6.93147180369123816490e-01-((poly-exponent_value*1.90821492927058770002e-10)-fraction);}
	}
	ratio = fraction/(2.0+fraction);
	exponent_value = (double)exponent;
	ratio_sq = ratio*ratio;
	i = high_word-0x6147a;
	ratio_pow4 = ratio_sq*ratio_sq;
	j = 0x6b851-high_word;
	even_terms= ratio_pow4*(3.999999999940941908e-01+ratio_pow4*(2.222219843214978396e-01+ratio_pow4*1.531383769920937332e-01));
	odd_terms= ratio_sq*(6.666666666666735130e-01+ratio_pow4*(2.857142874366239149e-01+ratio_pow4*(1.818357216161805012e-01+ratio_pow4*1.479819860511658591e-01)));
	i |= j;
	poly = odd_terms+even_terms;
	if(i>0) {
	    half_square=0.5*fraction*fraction;
	    if(exponent==0) return fraction-(half_square-ratio*(half_square+poly)); else
		     return exponent_value*6.93147180369123816490e-01-((half_square-(ratio*(half_square+poly)+exponent_value*1.90821492927058770002e-10))-fraction);
	} else {
	    if(exponent==0) return fraction-ratio*(fraction-poly); else
		     return exponent_value*6.93147180369123816490e-01-((ratio*(fraction-poly)-exponent_value*1.90821492927058770002e-10)-fraction);
	}
}
