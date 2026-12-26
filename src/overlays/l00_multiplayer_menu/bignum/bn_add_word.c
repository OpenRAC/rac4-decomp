/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union {
    u64 v;
    u32 halves[2];
} BnWord;

typedef struct {
    BnWord *words;
    s32 word_count;
    s32 capacity;
    s32 negative;
} Bignum;

extern int bn_expand(int a1, int a2);
extern s32 bn_sub_word(Bignum *a0, u64 a1);

/* Adds a 64-bit word to a signed bignum, switching to subtraction when it is negative. Returns 0
   if it cannot grow. */
s32 bn_add_word(Bignum *bn, u64 word)
{
    s32 i;
    s32 words_needed;
    u64 sum;

    if (word == 0) {
        return 1;
    }
    if (bn->negative != 0) {
        if (bn->word_count >= 2) {
            s32 r;
            bn->negative = 0;
            r = bn_sub_word(bn, word);
            bn->negative = 1;
            return r;
        }
        sum = bn->words[0].v;
        if (sum > word) {
            bn->words[0].v = sum - word;
        } else if (sum < word) {
            bn->negative = 0;
            bn->words[0].v = word - sum;
        } else {
            bn->negative = 0;
            bn->word_count = 0;
        }
        return 1;
    }
    words_needed = bn->word_count + 1;
    if (((bn->capacity >= words_needed) ? (int)bn : bn_expand((int)bn, words_needed)) == 0) {
        return 0;
    }
    i = 0;
    bn->words[bn->word_count].v = 0;
    sum = bn->words[0].v + word;
    bn->words[0].v = sum;
    if (sum < word) {
        do {
            i++;
            sum = bn->words[i].v + 1;
            bn->words[i].v = sum;
        } while (sum == 0);
    }
    if (i >= bn->word_count) {
        bn->word_count = bn->word_count + 1;
    }
    return 1;
}
