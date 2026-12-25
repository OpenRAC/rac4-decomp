/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00513FA0. */
#include "common.h"
#include "names/pal/game.h"

extern void func_00410468(s32 *);
extern s32 bigint_mod(void *, void *, void *);
extern s32 bigint_compare(void *, void *);
typedef struct BigInt { s32 capacity; s32 count; u64 *words; s32 pad; } BigInt;
extern s32 bigint_copy(void *, void *);
extern void bigint_free(void *);

/* Computes the greatest common divisor of two big numbers by repeated remainders into result. Returns
   0, 0x10A when both are zero, or an error. */
s32 bigint_gcd(BigInt *a, BigInt *b, BigInt *result)
{
    BigInt t0, t1;
    BigInt *x;
    s32 error;
    s32 last;

    func_00410468((s32 *)&t0);
    func_00410468((s32 *)&t1);
    goto start;
again:
    error = bigint_mod(result, &t1, &t0);
    last = 2;
    if (error != 0) goto out;
    if (t0.words[t0.count - 1] == 0) goto done;
    error = bigint_mod(&t1, &t0, result);
    last = 1;
    if (error != 0) goto out;
loop:
    if (result->words[result->count - 1] == 0) goto done;
    error = bigint_mod(&t0, result, &t1);
    last = 0;
    if (error != 0) goto out;
    if (t1.words[t1.count - 1] != 0) goto again;
done:
    if (error == 0) {
        switch (last) {
        case 1:
            error = bigint_copy(&t0, result);
            break;
        case 2:
            error = bigint_copy(&t1, result);
            break;
        case 3:
            if (t0.words[t0.count - 1] == 0) {
                error = 0x10A;
            } else {
                error = bigint_copy(&t0, result);
            }
            break;
        }
    }
    goto out;
start:
    if (bigint_compare(a, b) >= 0) {
        error = bigint_copy(a, &t0);
        if (error != 0) goto out;
        x = b;
    } else {
        error = bigint_copy(b, &t0);
        if (error != 0) goto out;
        x = a;
    }
    error = bigint_copy(x, result);
    last = 3;
    if (error == 0) goto loop;
out:
    bigint_free(&t0);
    bigint_free(&t1);
    return error;
}
