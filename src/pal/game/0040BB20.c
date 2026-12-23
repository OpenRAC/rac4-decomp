/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050DFA0. */
#include "common.h"

typedef struct {
    u8 *data;
    u32 remaining;
} Cursor;

extern s32 func_0040A780(void *, u32, u32, u8 *, u32);
extern u8 D_003CD420[];

s32 func_0040BB20__pal(void *a0, u32 a1, u32 a2, const Cursor *in)
{
    Cursor c;
    s32 r;

    c = *in;
    while (c.remaining && *c.data == 0) {
        c.remaining--;
        c.data++;
    }
    if (!c.remaining || (*c.data & 0x80)) {
        r = func_0040A780(a0, a1 | 0x800, a2, D_003CD420, 1);
        if (r)
            return r;
    }
    return func_0040A780(a0, a1, a2, c.data, c.remaining);
}
