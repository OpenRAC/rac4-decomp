#include "common.h"
#include "names/levels.h"

extern s32 func_L01_00513E78();
extern s32 moby_pool_release(void *object);
s32 D_00221740 = 0;
s32 D_00221744 = 0;
s32 D_00221748 = 0;
s32 D_00221750 = 0;
s32 D_00221758 = 0;
s32 D_00221760 = 0;

/* One-time init of an object's extra block, then calls the update function. */
void func_L01_004570B0(u8 *o) {
    s32 *p = *(s32 **)(o + 0xAC);
    if (o[0x20] == 0) {
        o[0x20] = 1;
        p[5] = (s32)&D_00221750;
        p[4] = (s32)&D_00221758;
        p[3] = 2;
        p[1] = D_00221740;
        p[6] = D_00221744;
        p[7] = D_00221748;
        p[2] = (s32)&D_00221760;
        p[0] = 0;
        p[8] = D_00221744;
        moby_pool_release(o);
    }
    func_L01_00513E78(o);
}
