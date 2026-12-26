/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s64 bn_mul_add_words(s64 *, s64 *, s32, s64);
s64 bn_mul_words(s64 *, s64 *, s32, s64);

/* Multi-word multiply: dst = a (na words) * b (nb words), row by row. */
void bn_mul_normal(s64 *dst, s64 *a, s32 na, s64 *b, s32 nb) {
    s64 *row;

    if (na < nb) {
        s32 tn;
        s64 *tp;
        tn = na; na = nb; nb = tn;
        tp = a; a = b; b = tp;
    }
    row = &dst[na];
    row[0] = bn_mul_words(dst, a, na, b[0]);
    for (;;) {
        if (--nb <= 0) return;
        row[1] = bn_mul_add_words(&dst[1], a, na, b[1]);
        if (--nb <= 0) return;
        row[2] = bn_mul_add_words(&dst[2], a, na, b[2]);
        if (--nb <= 0) return;
        row[3] = bn_mul_add_words(&dst[3], a, na, b[3]);
        if (--nb <= 0) return;
        row[4] = bn_mul_add_words(&dst[4], a, na, b[4]);
        row += 4;
        dst += 4;
        b += 4;
    }
}
