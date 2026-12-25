/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern void func_00150370(s32 *arg0);
extern void (*D_0016F744_[])(s32);

/* Releases the three synthesis states behind the arguments and frees them. */
s32 voice_release_synths(u32 **first, u32 **second, u32 **third) {
    u32 *p0;
    u32 *p1;
    u32 *p2;
    u32 *q;

    p0 = *third;
    p2 = *first;
    p1 = *second;
    if (p0 != 0) {
        func_00150370((s32 *)p0);
        D_0016F744_[0]((s32)p0);
    }
    if (p1 != 0) {
        func_00150370((s32 *)p1);
        D_0016F744_[0]((s32)p1);
    }
    if (p2 != 0) {
        func_00150370((s32 *)p2);
        q = (u32 *)p2[1];
        if (q != 0) {
            D_0016F744_[0]((s32)q);
            p2[1] = 0;
        }
        D_0016F744_[0]((s32)p2);
    }
    return 0;
}
