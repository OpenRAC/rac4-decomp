/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 capacity, count;
    u64 *limbs;
} Big;

extern u64 func_0012FE48(u64, u64);
extern s32 bigint_grow_discard(s32, Big *);
extern void mem_set_checked(void *, s32, u32);
extern void bn_mul_add_word(u64, Big *, s32, s32, Big *, s32);
extern s32 bigint_shift_words_right(s32, Big *);
extern s32 bigint_trim(s32, Big *);
extern s32 bigint_compare(Big *, Big *);
extern s32 bigint_sub_in_place(Big *, Big *);

/* Montgomery multiplication: r = a * b * R^-1 mod m, interleaving the multiply and the reduction
   word by word with the per word constant, and subtracting m at the end when needed. Returns 0
   or an error. */
s32 montgomery_multiply(Big *a, Big *b, Big *modulus, u64 factor, Big *result)
{
    s32 n = modulus->count;
    s32 twice = 2 * n;
    s32 count, i, error;
    u64 *out, *input;

    if (result->capacity < twice + 3) {
        error = bigint_grow_discard(twice + 3, result);
        if (error)
            return error;
    }
    out = result->limbs;
    mem_set_checked(out, 0, n * 16 + 24);
    result->count = 1;
    count = a->count;
    input = a->limbs;
    for (i = 0; i < count; ++i) {
        bn_mul_add_word(input[i], b, 0, b->count, result, i);
        bn_mul_add_word(func_0012FE48(out[i], factor), modulus, 0, n, result, i);
    }
    for (; i < n; ++i)
        bn_mul_add_word(func_0012FE48(out[i], factor), modulus, 0, n, result, i);
    result->count = twice + 1;
    bigint_shift_words_right(n, result);
    bigint_trim(n, result);
    if (bigint_compare(result, modulus) >= 0) {
        error = bigint_sub_in_place(modulus, result);
        if (error)
            return error;
    }
    return 0;
}
