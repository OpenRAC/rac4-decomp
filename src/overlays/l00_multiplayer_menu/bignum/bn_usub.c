/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long *words;
    int word_count;
    int capacity;
} Bignum;

extern void bn_fix_top(Bignum *a);
extern Bignum *bn_expand(Bignum *a, int words);

/* Subtracts the magnitude of bignum b from that of a into result, ignoring signs. Returns 0 if a has
   fewer words than b or result cannot grow, else 1. */
int bn_usub(Bignum *result, Bignum *a, Bignum *b) {
    int a_words, b_words;
    unsigned long t1, t2, *a_data, *b_data, *result_data;
    int i, borrow;

    if (a->word_count < b->word_count) {
        return 0;
    }
    a_words = a->word_count;
    b_words = b->word_count;
    if (((a_words <= result->capacity) ? result : bn_expand(result, a_words)) == 0) return 0;

    a_data = a->words;
    b_data = b->words;
    result_data = result->words;

    borrow = 0;
    for (i = 0; i < b_words; i++) {
        t1 = *(a_data++);
        t2 = *(b_data++);
        if (borrow) {
            borrow = (t1 <= t2);
            t1 = (t1 - t2 - 1);
        } else {
            borrow = (t1 < t2);
            t1 = (t1 - t2);
        }
        *(result_data++) = t1;
    }
    if (borrow) {
        while (i < a_words) {
            i++;
            t1 = *(a_data++);
            t2 = (t1 - 1);
            *(result_data++) = t2;
            if (t1 > t2) break;
        }
    }
    if (result_data != a_data) {
        for (;;) {
            if (i++ >= a_words) break;
            result_data[0] = a_data[0];
            if (i++ >= a_words) break;
            result_data[1] = a_data[1];
            if (i++ >= a_words) break;
            result_data[2] = a_data[2];
            if (i++ >= a_words) break;
            result_data[3] = a_data[3];
            result_data += 4;
            a_data += 4;
        }
    }
    result->word_count = a_words;
    bn_fix_top(result);
    return 1;
}
