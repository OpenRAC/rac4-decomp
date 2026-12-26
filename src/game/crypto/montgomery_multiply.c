/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

extern void mem_set_checked(void *, s32, s32);
extern s32 bigint_compare(void *, void *);
extern s32 bigint_grow_discard(s32, void *);
extern void bn_mul_add_word(unsigned long, void *, s32, s32, void *, s32);
extern unsigned long func_0012FE48(unsigned long, unsigned long);
extern s32 bigint_shift_words_right();
extern s32 bigint_trim(s32, void *);
extern s32 bigint_sub_in_place(void *, void *);
typedef struct {
    s32 capacity;
    s32 count;
    unsigned long *words;
} BigInt;

/* Montgomery multiplication: r = a * b * R^-1 mod m, interleaving the multiply and the reduction
   word by word with the per word constant, and subtracting m at the end when needed. Returns 0
   or an error. */
s32 montgomery_multiply(BigInt *a, BigInt *b, BigInt *m, unsigned long mont_constant, BigInt *r) {
    s32 n;
    s32 n2;
    s32 i;
    s32 an;
    s32 error;
    unsigned long *ad;
    unsigned long *d;

    n = m->count;
    n2 = n * 2;
    if (r->capacity < n2 + 3) {
        error = bigint_grow_discard(n2 + 3, r);
        if (error != 0) {
            return error;
        }
    }
    d = r->words;
    i = 0;
    mem_set_checked(d, 0, n * 16 + 24);
    r->count = 1;
    an = a->count;
    ad = a->words;
    for (; i < an; i++) {
        bn_mul_add_word(ad[i], b, 0, b->count, r, i);
        bn_mul_add_word(func_0012FE48(d[i], mont_constant), m, 0, n, r, i);
    }
    for (; i < n; i++) {
        bn_mul_add_word(func_0012FE48(d[i], mont_constant), m, 0, n, r, i);
    }
    r->count = n2 + 1;
    bigint_shift_words_right(n, r);
    bigint_trim(n, r);
    if (bigint_compare(r, m) >= 0) {
        error = bigint_sub_in_place(m, r);
        if (error != 0) {
            return error;
        }
    }
    return 0;
}
