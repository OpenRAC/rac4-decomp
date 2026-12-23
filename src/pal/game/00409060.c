/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

extern s32 func_00403380(void *, void *, s32);

s32 func_00409060__pal(Buffer *a, Buffer *b)
{
    s32 equal = 0;

    if (a->f4 == b->f4) {
        equal = func_00403380(a->f0, b->f0, a->f4) == 0;
    }
    return equal;
}
