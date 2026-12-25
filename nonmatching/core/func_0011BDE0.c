/* Not matching yet: BYTES 93/424 (28 words differ) (tools/try_func.py func_0011BDE0 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
#include "common.h"

typedef union {
    double value;
    struct {
        u32 lsw;
        u32 msw;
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

extern double func_0011B7C8(double);

extern double D_00192108[];
extern double func_00130E90(double, long);
extern double func_00130DD0(double, double);

/* Base 10 logarithm of a double (fdlibm). */
double func_0011BDE0(double x)
{
	double y,z;
	s32 i,k,hx;
	u32 lx;

	EXTRACT_WORDS(hx,lx,x);

        k=0;
        if (hx < 0x00100000) {                  /* x < 2**-1022  */
            if (((hx&0x7fffffff)|lx)==0)
                return D_00192108[0]; /* log(+-0)=-inf */
            if (hx<0) return 0.0;         /*  */
            k -= 54; x *= 1.80143985094819840000e+16; /* scale subnormal x */
	    GET_HIGH_WORD(hx,x);
        }
	if (hx >= 0x7ff00000) return func_00130DD0(x, x);
	k += (hx>>20)-1023;
	i  = ((u32)k&0x80000000)>>31;
        hx = (hx&0x000fffff)|((0x3ff-i)<<20);
        y  = (double)(k+i);
	SET_HIGH_WORD(x,hx);
	x  = func_0011B7C8(x);
	z  = func_00130E90(y, 0x3D59FEF311F12B36LL);
	z  = func_00130DD0(z, func_00130E90(x, 0x3FDBCB7B1526E50ELL));
	return func_00130DD0(z, func_00130E90(y, 0x3FD34413509F6000LL));
}
