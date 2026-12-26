/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u64 *limbs;
    s32 top;
    s32 f8;
    s32 is_negative;
} Type1;

/* Signed comparison of two bignums, returning -1, 0 or 1. A null pointer compares as greater
   than a number. */
s32 bn_cmp(Type1 *a, Type1 *b) {
    s32 i;
    s32 greater_result;
    s32 less_result;
    u64 t1;
    u64 t2;

    if (a == 0 || b == 0) {
        if (a != 0) {
            return -1;
        } else if (b != 0) {
            return 1;
        } else {
            return 0;
        }
    }
    if (a->is_negative != b->is_negative) {
        if (a->is_negative) {
            return -1;
        } else {
            return 1;
        }
    }
    if (a->is_negative == 0) {
        greater_result = 1;
        less_result = -1;
    } else {
        greater_result = -1;
        less_result = 1;
    }
    if (a->top > b->top) {
        return greater_result;
    }
    if (a->top < b->top) {
        return less_result;
    }
    for (i = a->top - 1; i >= 0; i--) {
        t1 = a->limbs[i];
        t2 = b->limbs[i];
        if (t1 > t2) {
            return greater_result;
        }
        if (t1 < t2) {
            return less_result;
        }
    }
    return 0;
}
