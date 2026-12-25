#include "common.h"
#include "names/levels.h"

extern s32 func_L01_00513E78();
extern s32 moby_pool_release(void *object);
s32 D_00221768 = 0;
s32 D_0022176C = 0;
s32 D_00221770 = 0;
s32 D_00221778[2] = {0, 0};
s32 D_00221780[2] = {0, 0};
s32 D_00221788[2] = {0, 0};

/* One-time init of an object's extra block, then calls the update function (twin of L01_00457000). */
void func_L01_00457160(u8 *o) {
    s32 *p = *(s32 **)(o + 0xAC);
    if (o[0x20] == 0) {
        o[0x20] = 1;
        p[5] = (s32)D_00221778;
        p[4] = (s32)D_00221780;
        p[3] = 2;
        p[1] = D_00221768;
        p[6] = D_0022176C;
        p[7] = D_00221770;
        p[2] = (s32)D_00221788;
        p[0] = 0;
        p[8] = D_0022176C;
        moby_pool_release(o);
    }
    func_L01_00513E78(o);
}
