/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00512488 and func_L39_00512510. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 length;
    u64 *limbs;
} LargeInteger;

extern s32 bigint_set_word(u64, LargeInteger *);
extern s32 bigint_copy(LargeInteger *, LargeInteger *);
extern s32 bigint_mul_mod(LargeInteger *, LargeInteger *, LargeInteger *, LargeInteger *);
extern void func_00410468(s32 *);
extern void bigint_free(LargeInteger *);
extern s32 bigint_mul(LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 bigint_divmod(LargeInteger *, LargeInteger *, LargeInteger *, LargeInteger *);
extern s32 func_00413B10__pal(s32);

s32 bigint_mod_square_mul(LargeInteger *, LargeInteger *, LargeInteger *, s32);

/* Handles a modular exponentiation whose exponent has fewer than two bits or equals 3: it sets
   the result to 1, copies the base, cubes it, or squares it. */
s32 bigint_mod_exp_small(LargeInteger *base, const LargeInteger *exponent, LargeInteger *modulus, LargeInteger *result, s32 bits, s32 cancel)
{
    if (bits < 2) {
        if (exponent->limbs[0] == 0) {
            return bigint_set_word(1, result);
        }
        return bigint_copy(base, result);
    }
    if (exponent->limbs[0] == 3) {
        return bigint_mod_square_mul(base, modulus, result, cancel);
    }
    return bigint_mul_mod(base, base, modulus, result);
}

/* Computes base cubed modulo the modulus: squares and reduces, then multiplies by the base and
   reduces again, polling the cancel record between. Returns 0 or an error. */
s32 bigint_mod_square_mul(LargeInteger *base, LargeInteger *modulus, LargeInteger *result, s32 cancel)
{
    LargeInteger square;
    LargeInteger quotient;
    s32 error;

    func_00410468((s32 *)&square);
    func_00410468((s32 *)&quotient);
    do {
        error = bigint_mul(base, base, &square);
        if (error != 0) {
            break;
        }
        error = bigint_divmod(&square, modulus, &quotient, result);
        if (error != 0) {
            break;
        }
        error = func_00413B10__pal(cancel);
        if (error != 0) {
            break;
        }
        error = bigint_mul(base, result, &square);
        if (error != 0) {
            break;
        }
        error = bigint_divmod(&square, modulus, &quotient, result);
    } while (0);
    bigint_free(&square);
    bigint_free(&quotient);
    return error;
}
