/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u64 *f0;
    s32 f4;
} Type1;

/* Compares the magnitudes of two bignums, ignoring sign; returns a negative value, 0 or a
   positive value. */
s32 bn_ucmp(Type1 *a, Type1 *b) {
    s32 i;
    u64 *a_words;
    u64 *b_words;
    u64 t1;
    u64 t2;

    i = a->f4 - b->f4;
    if (i != 0) {
        return i;
    }
    a_words = a->f0;
    b_words = b->f0;
    for (i = a->f4 - 1; i >= 0; i--) {
        t1 = a_words[i];
        t2 = b_words[i];
        if (t1 != t2) {
            return (t1 > t2) ? 1 : -1;
        }
    }
    return 0;
}
