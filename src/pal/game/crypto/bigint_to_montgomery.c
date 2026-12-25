/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00512CB0. */
#include "common.h"
#include "names/pal/game.h"

typedef struct BigInt {
    s32 capacity;
    s32 count;
    unsigned long *words;
} BigInt;

extern s32 bigint_grow_discard(s32, BigInt *);
extern s32 bigint_copy(BigInt *, BigInt *);
extern s32 bigint_shift_words_left(s32, BigInt *);
extern void bigint_free(BigInt *);

/* Converts a to Montgomery form for modulus `modulus`: shifts it up by as many words as modulus has and
   reduces. Returns 0x108 when a is not below modulus, else 0 or an error. */
s32 bigint_to_montgomery(BigInt *value, BigInt *modulus, BigInt *result) {
    BigInt shifted;
    BigInt *t;
    s32 words_in_modulus = modulus->count;
    s32 i;
    s32 error;
    s32 m;

    if (words_in_modulus < value->count) {
        return 0x108;
    }
    if (words_in_modulus == value->count) {
        for (i = words_in_modulus - 1; i >= 0; i--) {
            if (modulus->words[i] != value->words[i]) {
                break;
            }
        }
        if (i < 0) {
            return 0x108;
        }
        if (modulus->words[i] < value->words[i]) {
            return 0x108;
        }
    }
    do { m = words_in_modulus * 2; } while (0);
    t = &shifted;
    m += 1;
    func_00410468((s32 *)t);
    error = bigint_grow_discard(m, t);
    if (error == 0) {
        error = bigint_copy(value, t);
        if (error == 0) {
            error = bigint_shift_words_left(words_in_modulus, t);
            if (error == 0) {
                error = bigint_mod(t, modulus, result);
            }
        }
    }
    bigint_free(t);
    return error;
}
