/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 capacity, count; u64 *words; } BigInt;
s32 bigint_grow_discard(s32, BigInt *);
s32 bigint_trim(s32, BigInt *);
extern void mem_copy_checked(void *, const void *, u32);

/* r = a - b on 64-bit limbs; 0x109 when a < b or on a final borrow */
s32 bigint_sub(BigInt *a, BigInt *b, BigInt *r) {
    s32 m = b->count;
    s32 n = a->count;
    u64 *b_words = b->words;
    u64 *a_words = a->words;
    u64 *r_words;
    s32 i;
    s32 j;
    s32 borrow;
    s32 error;

    if (n < m) {
        return 0x109;
    }
    if (r->capacity < n) {
        error = bigint_grow_discard(n + 1, r);
        if (error != 0) {
            return error;
        }
    }
    r_words = r->words;
    r_words[0] = a_words[0] - b_words[0];
    borrow = a_words[0] < r_words[0];
    for (i = 1; i < m; i++) {
        u64 t = a_words[i] - b_words[i];
        r_words[i] = t;
        if (!borrow) {
            borrow = a_words[i] < t;
        } else {
            r_words[i] = t - 1;
            borrow = a_words[i] <= t - 1;
        }
    }
    if (i == n) {
        if (borrow) {
            return 0x109;
        }
        return bigint_trim(n - 1, r);
    }
    if (!borrow) {
        mem_copy_checked(r_words + i, a_words + i, (n - i) * 8);
        r->count = n;
        return 0;
    }
    for (j = i; j < n; j++) {
        r_words[j] = a_words[j] - borrow;
        borrow = a_words[j] < r_words[j];
    }
    if (borrow) {
        return 0x109;
    }
    while (r->words[n - 1] == 0 && n > 1) {
        n--;
    }
    r->count = n;
    return 0;
}
