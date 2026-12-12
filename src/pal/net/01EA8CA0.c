/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 lo; s32 hi; } Pair;

extern s32 func_01EA79F8(s32, s32 *, Pair, s32);
extern s32 D_001B23B0[];

/* Clear the output before querying the active context. */
s32 func_01EA8CA0__pal(s32 *arg0, Pair arg1, s32 arg2)
{
    *arg0 = 0;
    if (D_001B23B0[0]) {
        return func_01EA79F8(D_001B23B0[1], arg0, arg1, arg2);
    }
    return 5;
}
