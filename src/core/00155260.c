/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    u8 f0;
    u8 key;
    s16 h[4];
} Type1;

// Swaps records i and j of v.
static inline void swap(Type1 *v, s32 i, s32 j) {
    Type1 t;

    t = v[i];
    v[i] = v[j];
    v[j] = t;
}

// Quicksort of 10-byte records by the byte at offset 1: swap the middle record into v[lo], partition, recurse on both sides.
void func_00155260(Type1 *v, s32 lo, s32 hi) {
    s32 i;
    s32 last;

    if (lo < hi) {
        swap(v, lo, (lo + hi) / 2);
        last = lo;
        for (i = lo + 1; i <= hi; i++) {
            if (v[i].key < v[lo].key) {
                swap(v, ++last, i);
            }
        }
        swap(v, lo, last);
        func_00155260(v, lo, last - 1);
        func_00155260(v, last + 1, hi);
    }
}
