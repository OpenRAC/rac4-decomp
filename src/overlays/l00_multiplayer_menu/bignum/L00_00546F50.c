/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    unsigned long long *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

extern int bn_expand(int a1, int a2);

/* C adapted from rac3-decomp func_L39_0050B140 */
/* Sets a bit, growing the array and clearing newly used words as needed. */
s32 func_L00_00546F50(Type1 *arg0, s32 arg1)
{
    s32 index, position, i;

    index = arg1 / 64;
    position = arg1 % 64;
    if (arg0->f4 <= index) {
        if (((index + 1 <= arg0->f8) ? arg0 : (Type1 *)bn_expand((int)arg0, index + 1)) == 0) {
            return 0;
        }
        for (i = arg0->f4; i < index + 1; i++) {
            arg0->f0[i] = 0;
        }
        arg0->f4 = index + 1;
    }
    arg0->f0[index] |= ((unsigned long long)1) << position;
    return 1;
}
