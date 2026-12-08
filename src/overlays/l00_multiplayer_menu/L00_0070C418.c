#include "common.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern Type1 D_004B7210[];

/* C adapted from rac3-decomp func_L39_006CC1C0 */
void func_L00_0070C418(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 i;
    s32 mask;

    i = 0;
    mask = D_004B7210[arg0].f8;
    *arg1 = mask;
    *arg2 = -1;
    if (!(mask & 1)) goto next;
    *arg2 = 0;
    return;
    for (;;) {
next:
        i++;
        if (i >= 32) return;
        if (!(((long)(u32)D_004B7210[arg0].f8 >> i) & 1)) continue;
        *arg2 = i;
        return;
    }
}
