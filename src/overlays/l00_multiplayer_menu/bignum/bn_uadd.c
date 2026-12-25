/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef union Type2 { u64 q; int i; } Type2;

typedef struct BigNum {
    int words;
    int used;
    int capacity;
} BigNum;

extern int bn_expand(BigNum *a1, int a2);
extern u64 bn_add_words(u64 *, u64 *, u64 *, int);

/* Adds the magnitudes of two big numbers into result, with carry, ignoring signs. Returns 1, or 0
   when result cannot grow. */
int BN_uadd(BigNum *result, BigNum *lhs, BigNum *rhs)
{
    int i;
    int max, min;
    u64 *lhs_words, *rhs_words, *result_words, carry, word;
    BigNum *swap;

    if (lhs->used < rhs->used) {
        swap = lhs; lhs = rhs; rhs = swap;
    }
    max = lhs->used;
    min = rhs->used;

    if ((max + 1 <= result->capacity ? (int)result : bn_expand(result, max + 1)) == 0)
        return 0;

    result->used = max;

    lhs_words = (u64 *)lhs->words;
    rhs_words = (u64 *)rhs->words;
    result_words = (u64 *)result->words;
    carry = 0;

    carry = bn_add_words(result_words, lhs_words, rhs_words, min);
    result_words += min;
    lhs_words += min;
    rhs_words += min;
    i = min;

    if (carry) {
        while (i < max) {
            i++;
            word = *(lhs_words++);
            if ((*(result_words++) = word + 1) >= word) {
                carry = 0;
                break;
            }
        }
        if (i >= max && carry) {
            *(result_words++) = 1;
            ((Type2 *)&result->used)->i++;
        }
    }
    if (result_words != lhs_words) {
        for (; i < max; i++)
            *(result_words++) = *(lhs_words++);
    }
    return 1;
}
