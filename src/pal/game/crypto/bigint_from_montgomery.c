/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00512E18. */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 capacity; s32 count; unsigned long *words; } BigInt;
extern void func_00410468(s32 *);
extern s32 bigint_grow_discard(s32, BigInt *);
extern s32 montgomery_multiply(s32, BigInt *, s32, s32, s32);
extern void bigint_free(BigInt *);

/* Takes a number out of Montgomery form by Montgomery multiplying it by one. */
s32 bigint_from_montgomery(s32 value, s32 modulus, s32 mont_constant, s32 result) {
    BigInt one;
    s32 error;
    func_00410468((s32 *)&one);
    do {
        error = bigint_grow_discard(1, &one);
        if (error != 0) break;
        *one.words = 1;
        one.count = 1;
        error = montgomery_multiply(value, &one, modulus, mont_constant, result);
    } while (0);
    bigint_free(&one);
    return error;
}
