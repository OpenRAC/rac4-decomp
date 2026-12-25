/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    s32 words;
} BigInt;

extern s32 bigint_mod_exp_crt(void *, s32, BigInt *, BigInt *, s32, s32, s32);

/* Packs two pairs of big number records into arrays of two and runs bigint_mod_exp_crt on them. */
s32 bigint_mod_exp_pair(void *input, BigInt *modulus0, BigInt *modulus1, BigInt *exponent0, BigInt *exponent1, s32 coefficients, s32 result, s32 cancel)
{
    BigInt moduli[2];
    BigInt exponents[2];

    moduli[0] = *modulus0;
    moduli[1] = *modulus1;
    exponents[0] = *exponent0;
    exponents[1] = *exponent1;
    return bigint_mod_exp_crt(input, 2, moduli, exponents, coefficients, result, cancel);
}
