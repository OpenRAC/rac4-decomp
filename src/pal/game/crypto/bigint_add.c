/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity;
    s32 count;
    u64 *words;
} BigInt;

extern s32 bigint_grow_discard(s32, BigInt *);
extern s32 bigint_grow_keep(s32, BigInt *);

/* Adds two multi-word numbers of 64-bit limbs: r = a + b. */
s32 bigint_add(BigInt *a, BigInt *b, BigInt *r) {
    u64 *longer;
    u64 *shorter;
    u64 *d;
    s32 max;
    s32 min;
    s32 i;
    s32 error;
    u64 carry;
    u64 t;
    u64 s;
    u64 v;

    if (a->count >= b->count) {
        longer = a->words;
        max = a->count;
        shorter = b->words;
        min = b->count;
    } else {
        longer = b->words;
        max = b->count;
        shorter = a->words;
        min = a->count;
    }
    if (r->capacity < max) {
        error = bigint_grow_discard(max + 1, r);
        if (error != 0) {
            return error;
        }
        /* `bigint_grow_discard` reallocates the limbs */
        d = r->words;
    } else {
        d = r->words;
    }
    carry = 0;
    for (i = 0; i < min; i++) {
        t = *shorter + *longer++;
        s = t + carry;
        carry = 0;
        *d++ = s;
        if (t < *shorter++ || s < t) {
            carry = 1;
        }
    }
    for (; i < max; i++) {
        v = *longer + carry;
        *d++ = v;
        carry = v < *longer++;
    }
    r->count = i;
    if (carry == 0) {
        return 0;
    }
    i++;
    if (r->capacity < i) {
        error = bigint_grow_keep(i, r);
        if (error != 0) {
            return error;
        }
    }
    r->count = i;
    r->words[max] = 1;
    return 0;
}
