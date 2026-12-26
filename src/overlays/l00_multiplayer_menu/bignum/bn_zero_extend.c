/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern int bn_expand(int a1, int a2);

typedef struct {
    unsigned long *limbs;
    s32 top;
    s32 capacity;
} Type1;

/* grows a bit set to n words and zeroes the new words */
void bn_zero_extend(Type1 *s, s32 n) {
    s32 i;
    if (s->top < n) {
        if (s->capacity < n) {
            bn_expand((int)s, n);
        }
        for (i = s->top; i < n; i++) {
            s->limbs[i] = 0;
        }
    }
}
