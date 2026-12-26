/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-strength-reduce */
#include "pal/l00_big_integer.h"
#include "names/pal/levels.h"

/* Signed comparison of two bignums, returning -1, 0 or 1. A null pointer compares as greater
   than a number. */
s32 bn_cmp(const PalBigInteger *left, const PalBigInteger *right)
{
    s32 greater;
    s32 less;
    s32 i;
    s32 result;
    const u64 *leftWords;
    const u64 *rightWords;

    if (left == NULL || right == NULL) {
        result = -1;
        if (left != NULL) {
            goto done;
        }
        return right != NULL;
    }

    if (left->negative != right->negative) {
        return left->negative == 0 ? 1 : -1;
    }
    if (left->negative == 0) {
        greater = 1;
        less = -1;
    } else {
        greater = -1;
        less = 1;
    }

    if (left->count > right->count) {
        return greater;
    }
    if (left->count < right->count) {
        return less;
    }

    i = left->count - 1;
    result = 0;
    if (i < 0) {
        goto done;
    }

    leftWords = left->words;
    rightWords = right->words;
    do {
        if (leftWords[i] > rightWords[i]) {
            return greater;
        }
        if (leftWords[i] < rightWords[i]) {
            return less;
        }
    } while (--i >= 0);
    result = 0;
done:
    return result;
}
