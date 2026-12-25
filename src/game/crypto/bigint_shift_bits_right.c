/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

typedef struct { s32 capacity; s32 count; u64 *words; } BigInt;
extern s32 bigint_shift_words_right(s32, BigInt *);
/* Shifts a big number down by the given number of bits and drops the top word if it becomes
   zero. Returns 0 or an error. */
s32 bigint_shift_bits_right(s32 bits, BigInt *number) {
    s32 error;
    s32 whole_words;
    s32 n, cnt, sh;
    u64 *p, *d;
    u64 v;
    if (bits <= 0) {
        return 0;
    }
    if (bits >= 64) {
        whole_words = bits / 64;
        error = bigint_shift_words_right(whole_words, number);
        if (error != 0) {
            return error;
        }
        bits -= whole_words * 64;
        if (bits == 0) {
            return error;
        }
    }
    sh = 64 - bits;
    n = number->count - 1;
    d = number->words;
    if (n > 0) {
        p = d;
        cnt = n;
        do {
            cnt--;
            *p = (p[0] >> bits) | (p[1] << sh);
            p++;
        } while (cnt != 0);
    }
    v = d[n] >> bits;
    d[n] = v;
    if (v == 0) {
        if (n == 0) {
            return 0;
        }
        number->count = number->count - 1;
    }
    return 0;
}
