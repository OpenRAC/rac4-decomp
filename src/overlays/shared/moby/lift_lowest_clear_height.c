#include "common.h"
#include "names/levels.h"

extern void *func_L00_005F2FB8(void);
extern f32 lift_height_over_moby();
extern u8 *D_363038[];

/* Returns the largest of the given height and the heights that players' mobys and four other
   mobys under the lift require it to stay above. */
f32 lift_lowest_clear_height(s32 lift, f32 height) {
    s32 i;
    u8 **slot = D_363038;
    f32 top;
    u8 *player = *slot;
    for (i = 9; i >= 0; i--) {
        if (player != 0) {
            top = lift_height_over_moby(lift, *(s32 *)(player + 0x2EF0));
            if (height < top) height = top;
        }
        slot++;
        player = *slot;
    }
    for (i = 0; i < 4; i++) {
        s32 a = *(s32 *)((u8 *)func_L00_005F2FB8() + (i << 2) + 0x1D0);
        if (a != 0) {
            top = lift_height_over_moby(lift, a);
            if (height < top) height = top;
        }
    }
    return height;
}
