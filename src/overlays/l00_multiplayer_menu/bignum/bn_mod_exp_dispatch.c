/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void bn_zero_extend(void *, s32);
extern void *bn_copy(void *a, void *b);
extern int BN_set_word(void *a, s32 w);

/* Modular exponentiation front end: writes 0 for a zero base, 1 for a zero exponent and the base
   for an exponent of 1, otherwise zero extends the base and calls the method table's routine. */
s32 bn_mod_exp_dispatch(s32 **object, void *result, s32 *base, s32 *exponent, s32 a4, s32 a5)
{
    if (base[1] == 0 || (base[1] == 1 && *(s64 *)base[0] == 0)) {
        BN_set_word(result, 0);
        return 0;
    }
    if (exponent != 0) {
        if (exponent[1] == 0 || (exponent[1] == 1 && *(s64 *)exponent[0] == 0)) {
            BN_set_word(result, 1);
            return 0;
        }
        if (exponent[1] == 1 && *(s64 *)exponent[0] == 1) {
            bn_copy(result, base);
            return 0;
        }
    }
    bn_zero_extend(base, (*object)[0]);
    return ((s32 (*)(void *, void *, void *, void *, s32))((*object)[3]))(object, result, base, exponent, a5);
}
