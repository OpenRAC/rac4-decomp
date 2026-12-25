/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0[4];
} BigInt;

extern void func_00410468(BigInt *);
extern s32 bigint_mul(void *, void *, BigInt *);
extern s32 bigint_mod(BigInt *, void *, void *);
extern void bigint_free(BigInt *);

/* Multiplies two big numbers and reduces the product by a modulus into the result. Returns 0 or
   an error. */
s32 bigint_mul_mod(void *a, void *b, void *modulus, void *result_out)
{
    BigInt product;
    s32 error;

    func_00410468(&product);
    error = bigint_mul(a, b, &product);
    if (error == 0) {
        error = bigint_mod(&product, modulus, result_out);
    }
    bigint_free(&product);
    return error;
}
