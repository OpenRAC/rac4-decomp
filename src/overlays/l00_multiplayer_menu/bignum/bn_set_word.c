/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern int bn_expand(int a1, int a2);

typedef struct Inner {
    s64 low_limb;
} Inner;

typedef struct Obj {
    Inner *limbs;
    s32 top;
    s32 capacity;
    s32 is_negative;
} Obj;

// Stores a 64-bit value in the object and sets a flag when that value is nonzero.
s32 BN_set_word(Obj *a0, Inner a1) {
    s32 i, n;

    if ((1 <= a0->capacity ? (int)a0 : bn_expand((int)a0, 2)) == 0) {
        return 0;
    }
    n = sizeof(Inner) / 8;
    a0->is_negative = 0;
    a0->top = 0;
    a0->limbs[0] = a1;
    if (a0->limbs[0].low_limb != 0) {
        a0->top = 1;
    }
    for (i = 1; i < n; i++) {
        a1.low_limb = 0;
        a0->limbs[i] = a1;
        if (a0->limbs[i].low_limb != 0) {
            a0->top = i + 1;
        }
    }
    return 1;
}
