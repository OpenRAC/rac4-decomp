/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;
extern s32 bigint_shift_words_left(s32, BigInt *);
extern s32 bigint_grow_keep(s32, BigInt *);
/* Shifts a big number up by the given number of bits, growing it when bits carry out of the top.
   Returns 0 or an error. */
s32 bigint_shift_bits_left(s32 bits, BigInt *number) {
    s32 error = 0;
    s32 whole_words, n, sh, i, t;
    u64 *d;
    u64 top, v;
    if (bits <= 0) {
        return 0;
    }
    if (bits >= 64) {
        whole_words = bits / 64;
        error = bigint_shift_words_left(whole_words, number);
        if (error != 0) {
            return error;
        }
        bits -= whole_words * 64;
        if (bits == 0) {
            return error;
        }
    }
    n = number->count;
    sh = 64 - bits;
    d = number->words;
    top = d[n - 1] >> sh;
    if (top != 0) {
        if (number->capacity < n + 1) {
            error = bigint_grow_keep(n + 2, number);
            if (error != 0) {
                return error;
            }
            d = number->words;
        }
        d[n] = top;
        number->count = number->count + 1;
        d = number->words;
    }
    n--;
    if (n == 0) {
        d[0] <<= bits;
        return 0;
    }
    t = n;
    d[n--] <<= bits;
    if (t > 0) {
        do {
            v = d[n];
            d[n] = v << bits;
            d[n + 1] |= v >> sh;
        } while (n-- > 0);
    }
    return 0;
}
