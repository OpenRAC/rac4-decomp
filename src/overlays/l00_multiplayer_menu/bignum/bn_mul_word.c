/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Bignum {
    unsigned long *words;
    s32 word_count;
    s32 capacity;
} Bignum;
extern int bn_expand(int a1, int a2);
extern unsigned long bn_mul_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

/* Multiplies a bignum in place by a 64-bit word, appending the carry word. Returns 0 if it
   cannot grow. */
s32 bn_mul_word(Bignum *bn, unsigned long word) {
    unsigned long carry;

    if (bn->word_count == 0) {
        return 1;
    }
    carry = bn_mul_words(bn->words, bn->words, bn->word_count, word);
    if (carry != 0) {
        if (bn->capacity < bn->word_count + 1 && bn_expand((int)bn, bn->word_count + 1) == 0) {
            return 0;
        }
        bn->words[bn->word_count++] = carry;
    }
    return 1;
}
