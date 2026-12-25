/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern int BN_div(void *dv, void *rm, void *m, void *d, void *ctx);

/* Computes the remainder of m divided by d into rm, using ctx for scratch bignums; calls the
   bignum division with no quotient output. */
int bn_mod(void *remainder, void *dividend, void *divisor, void *ctx)
{
    return BN_div(0, remainder, dividend, divisor, ctx);
}
