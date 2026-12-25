/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern u64 func_0012FE48(u64, u64);
extern s64 bn_div_words(s64, s64, s64);

/* Divides a bignum in place by a word, top word first, drops a zero top word and returns the
   remainder. */
u64 bn_div_word(s32 *bn, u64 divisor) {
    s32 word_count;
    s32 i;
    u64 remainder;
    u64 word;
    u64 quotient;

    word_count = bn[1];
    if (word_count == 0) {
        return 0;
    }
    remainder = 0;
    for (i = word_count - 1; i >= 0; i--) {
        word = ((u64 *)bn[0])[i];
        quotient = bn_div_words(remainder, word, divisor);
        remainder = word - func_0012FE48(quotient, divisor);
        ((u64 *)bn[0])[i] = quotient;
    }
    word_count = bn[1];
    if (word_count > 0 && ((u64 *)bn[0])[word_count - 1] == 0) {
        bn[1] = word_count - 1;
    }
    return remainder;
}
