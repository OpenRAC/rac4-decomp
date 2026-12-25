/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u64 *words;
    s32 word_count;
    s32 capacity;
    s32 negative;
} Bignum;

extern int BN_uadd(Bignum *r, Bignum *a, Bignum *b);
extern int bn_usub(Bignum *r, Bignum *a, Bignum *b);
extern int bn_expand(int a1, int a2);
extern s32 bn_ucmp();

/* Signed bignum subtraction r = a - b: adds or subtracts magnitudes according to the two sign
   flags. Returns 0 on failure, else 1. */
s32 bn_sub(Bignum *result, Bignum *a, Bignum *b)
{
    s32 add_magnitudes = 0;
    s32 result_negative = 0;
    s32 max_words;

    if (a->negative != 0) {
        if (b->negative != 0) {
            Bignum *t = a;
            a = b;
            b = t;
        } else {
            add_magnitudes = 1;
            result_negative = 1;
        }
    } else {
        add_magnitudes = b->negative != 0;
    }

    if (add_magnitudes) {
        if (!BN_uadd(result, a, b)) {
            return 0;
        }
        result->negative = result_negative;
    } else {
        max_words = a->word_count > b->word_count ? a->word_count : b->word_count;
        if ((result->capacity < max_words ? bn_expand((int)result, max_words) : (int)result) == 0) {
            return 0;
        }
        if (bn_ucmp(a, b) < 0) {
            if (!bn_usub(result, b, a)) {
                return 0;
            }
            result->negative = 1;
        } else {
            if (!bn_usub(result, a, b)) {
                return 0;
            }
            result->negative = 0;
        }
    }
    return 1;
}
