/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u64 *f8;
} Type1;

extern s32 func_004105C0__pal(s32, Type1 *);
extern s32 func_004104C8(s32, Type1 *);

/* Adds two multi-word numbers of 64-bit limbs: r = a + b. */
s32 func_0040EB70__pal(Type1 *a, Type1 *b, Type1 *r) {
    u64 *big;
    u64 *small;
    u64 *d;
    s32 max;
    s32 min;
    s32 i;
    s32 err;
    u64 carry;
    u64 t;
    u64 s;
    u64 v;

    if (a->f4 >= b->f4) {
        big = a->f8;
        max = a->f4;
        small = b->f8;
        min = b->f4;
    } else {
        big = b->f8;
        max = b->f4;
        small = a->f8;
        min = a->f4;
    }
    if (r->f0 < max) {
        err = func_004105C0__pal(max + 1, r);
        if (err != 0) {
            return err;
        }
        /* func_004105C0__pal reallocates the limbs */
        d = r->f8;
    } else {
        d = r->f8;
    }
    carry = 0;
    for (i = 0; i < min; i++) {
        t = *small + *big++;
        s = t + carry;
        carry = 0;
        *d++ = s;
        if (t < *small++ || s < t) {
            carry = 1;
        }
    }
    for (; i < max; i++) {
        v = *big + carry;
        *d++ = v;
        carry = v < *big++;
    }
    r->f4 = i;
    if (carry == 0) {
        return 0;
    }
    i++;
    if (r->f0 < i) {
        err = func_004104C8(i, r);
        if (err != 0) {
            return err;
        }
    }
    r->f4 = i;
    r->f8[max] = 1;
    return 0;
}
