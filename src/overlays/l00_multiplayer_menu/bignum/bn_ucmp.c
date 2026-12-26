/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u64 *limbs;
    s32 top;
} Type1;

/* Compares the magnitudes of two bignums, ignoring sign; returns a negative value, 0 or a
   positive value. */
s32 bn_ucmp(Type1 *a, Type1 *b) {
    s32 i;
    u64 *a_words;
    u64 *b_words;
    u64 t1;
    u64 t2;

    i = a->top - b->top;
    if (i != 0) {
        return i;
    }
    a_words = a->limbs;
    b_words = b->limbs;
    for (i = a->top - 1; i >= 0; i--) {
        t1 = a_words[i];
        t2 = b_words[i];
        if (t1 != t2) {
            return (t1 > t2) ? 1 : -1;
        }
    }
    return 0;
}
