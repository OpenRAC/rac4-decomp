/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing -fno-optimize-sibling-calls */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;
extern u64 func_0012FE48(u64, u64);
extern s32 bigint_grow_discard(s32, BigInt *);
extern void mem_set_checked(void *, s32, s32);
extern void bn_mul_add_word(u64, BigInt *, s32, s32, BigInt *, s32);
extern s32 bigint_trim(s32, BigInt *);
extern s32 bigint_shift_bits_left(s32, BigInt *);
extern void bigint_square_words(BigInt *, BigInt *);
extern s32 bigint_shift_words_right(s32, BigInt *);
extern s32 bigint_compare(BigInt *, BigInt *);
extern s32 bigint_sub_in_place(BigInt *, BigInt *);
/* Squares a number in Montgomery form modulo modulus with constant mont_constant into result, using each cross product
   once and then reducing. Returns 0 or an error. */
s32 montgomery_square(BigInt *value, BigInt *modulus, u64 mont_constant, BigInt *result) {
    s32 words_in_modulus = modulus->count;
    s32 n2 = words_in_modulus * 2;
    s32 words_in_value, cnt, i, error, order;
    u64 *d;
    words_in_value = value->count;
    if (result->capacity < n2 + 3) {
        error = bigint_grow_discard(n2 + 3, result);
        if (error != 0) {
            return error;
        }
    }
    d = result->words;
    mem_set_checked(d, 0, words_in_modulus * 16 + 24);
    cnt = words_in_value - 1;
    result->count = 1;
    for (i = 0; i < cnt;) {
        bn_mul_add_word(value->words[i], value, i + 1, value->count - i - 1, result, i * 2 + 1);
        i++;
    }
    error = bigint_trim(n2, result);
    if (error != 0) {
        return error;
    }
    error = bigint_shift_bits_left(1, result);
    if (error != 0) {
        return error;
    }
    bigint_square_words(value, result);
    for (i = 0; i < words_in_modulus; i++) {
        bn_mul_add_word(func_0012FE48(d[i], mont_constant), modulus, 0, words_in_modulus, result, i);
    }
    result->count = n2 + 1;
    bigint_shift_words_right(words_in_modulus, result);
    bigint_trim(words_in_modulus, result);
    order = bigint_compare(modulus, result);
    if (order < 0) {
        error = bigint_sub_in_place(modulus, result);
        if (error != 0) {
            return error;
        }
    } else if (order == 0) {
        result->words[0] = 0;
        result->count = 1;
    }
    return 0;
}
