/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
    s32 fC;
} BigInt;

extern void func_00410468(BigInt *);
extern void bigint_free(BigInt *);
extern s32 bigint_compare(BigInt *, BigInt *);
extern s32 bigint_ext_gcd(BigInt *, BigInt *, s32, BigInt *, BigInt *);

/* Checks that value has an inverse modulo modulus: returns 0 when their greatest common divisor
   is 1, 0x10B when not, and 0x107 or 0x108 when value is not below the modulus. */
s32 bigint_check_inverse_exists(BigInt *value, BigInt *modulus, s32 cancel)
{
    BigInt coefficient0;
    BigInt divisor;
    s32 error;

    func_00410468(&coefficient0);
    func_00410468(&divisor);
    while (1) {
        if (bigint_compare(value, modulus) >= 0) {
            error = modulus->words[modulus->count - 1] == 0 ? 0x107 : 0x108;
            break;
        }
        error = bigint_ext_gcd(value, modulus, cancel, &coefficient0, &divisor);
        if (error != 0) {
            break;
        }
        if (divisor.count != 1) {
            error = 0x10B;
            break;
        }
        if (divisor.words[0] != 1) {
            error = 0x10B;
        }
        break;
    }
    bigint_free(&coefficient0);
    bigint_free(&divisor);
    return error;
}
