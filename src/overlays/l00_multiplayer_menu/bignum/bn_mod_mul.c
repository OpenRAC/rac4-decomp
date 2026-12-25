/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 bn_mod(s32, void *, s32, s32 *);
s32 func_L00_00538DE0(void *, s32, s32, s32 *);
s32 BN_sqr(void *, s32, s32 *);

/* Multiplies (or squares, when both operands are the same) two bignums into a pool temporary and
   reduces it modulo modulus into result. Returns nonzero on success. */
s32 bn_mod_mul(s32 result, s32 a, s32 b, s32 modulus, s32 *ctx) {
    s32 ret = 0;
    void *product;

    product = (char *)ctx + ((*ctx)++ * 20 + 4);
    if (a == b) {
        if (BN_sqr(product, b, ctx) == 0) {
            goto end;
        }
    } else if (func_L00_00538DE0(product, a, b, ctx) == 0) {
        goto end;
    }
    ret = bn_mod(result, product, modulus, ctx) != 0;
end:
    (*ctx)--;
    return ret;
}
