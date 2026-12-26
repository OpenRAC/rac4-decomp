/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union {
    unsigned long v;
} BnWord;

typedef struct {
    BnWord *words;
    int word_count;
    int capacity;
    int negative;
} Bignum;

extern Bignum *bn_expand(Bignum *a, int words);
extern int bn_add_word(Bignum *a, unsigned long w);

/* Subtracts a 64-bit word from a signed bignum, handling sign changes and borrow. Returns 0 on
   failure. */
int bn_sub_word(Bignum *bn, unsigned long word) {
    int i;
    unsigned long low_word;

    if (!word) return 1;
    if (bn->negative) {
        bn->negative = 0;
        i = bn_add_word(bn, word);
        bn->negative = 1;
        return i;
    }
    if (bn->word_count < 2) {
        if (bn->word_count == 0) {
            if ((1 <= bn->capacity ? bn : bn_expand(bn, 1)) == 0) return 0;
            bn->words[0].v = word;
            bn->negative = 1;
            bn->word_count = 1;
            return 1;
        }
        low_word = bn->words[0].v;
        if (low_word == word) {
            bn->word_count = 0;
        } else if (low_word > word) {
            bn->words[0].v = low_word - word;
        } else {
            bn->negative = 1;
            bn->words[0].v = word - low_word;
            return 1;
        }
    } else {
        i = 0;
        for (;;) {
            if (bn->words[i].v >= word) {
                bn->words[i].v -= word;
                break;
            } else {
                bn->words[i].v -= word;
                i++;
                word = 1;
            }
        }
        if ((bn->words[i].v == 0) && (i == (bn->word_count - 1)))
            bn->word_count--;
    }
    return 1;
}
