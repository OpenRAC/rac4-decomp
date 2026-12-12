/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 D_001694FC[];
extern s32 D_001B26C0[];
extern s32 D_001B2700[];

s32 func_01E9CFD0(s32 *a0, s32 *a1, s32 a2, s32 a3, s32 *a4, s32 a5);

/* Return the count or the corresponding error status. */
s32 func_01EB5540__pal(s32 arg0, s32 arg1, s32 *arg2)
{
    s32 local = 0;
    s32 res;

    if (!D_001694FC[0]) {
        return 5;
    }
    if (arg0 < 0) {
        return 2;
    }
    *arg2 = 0;
    res = func_01E9CFD0(D_001B26C0, D_001B2700, arg0, arg1, &local, 0);
    if (res < 0) {
        return 0xC350;
    }
    *arg2 = res;
    return 0;
}
