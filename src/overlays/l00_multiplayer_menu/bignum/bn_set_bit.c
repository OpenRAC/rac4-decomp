/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long long *limbs;
    s32 top;
    s32 capacity;
    s32 fC;
    s32 f10;
} Type1;

extern int bn_expand(int a1, int a2);

/* C adapted from rac3-decomp func_L39_0050B140 */
/* Sets a bit, growing the array and clearing newly used words as needed. */
s32 BN_set_bit(Type1 *arg0, s32 arg1)
{
    s32 index, position, i;

    index = arg1 / 64;
    position = arg1 % 64;
    if (arg0->top <= index) {
        if (((index + 1 <= arg0->capacity) ? arg0 : (Type1 *)bn_expand((int)arg0, index + 1)) == 0) {
            return 0;
        }
        for (i = arg0->top; i < index + 1; i++) {
            arg0->limbs[i] = 0;
        }
        arg0->top = index + 1;
    }
    arg0->limbs[index] |= ((unsigned long long)1) << position;
    return 1;
}
