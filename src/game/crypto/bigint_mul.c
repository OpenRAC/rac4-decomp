/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;
extern s32 bigint_grow_discard(s32, BigInt *);
extern void mem_set_checked(void *, s32, s32);
extern void bn_mul_add_word(u64, BigInt *, s32, s32, BigInt *, s32);
/* Stores the product of two big numbers in r, trimming leading zero words. Returns 0 or the
   allocation error. */
s32 bigint_mul(BigInt *a, BigInt *b, BigInt *result) {
    s32 bn = b->count;
    s32 an = a->count;
    s32 total = bn + an;
    s32 i;
    s32 error;
    u64 *d;
    if (result->capacity < total) {
        error = bigint_grow_discard(total, result);
        if (error != 0) {
            return error;
        }
    }
    d = result->words;
    mem_set_checked(d, 0, total * 8);
    for (i = 0; i < an; i++) {
        bn_mul_add_word(a->words[i], b, 0, bn, result, i);
    }
    while (total > 0 && d[--total] == 0) {
    }
    total++;
    result->count = total;
    return 0;
}
