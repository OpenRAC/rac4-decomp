#include "common.h"
s32 func_L01_0044D2B8(void *, s32, s32, void *, f32); /* extern */

/* Draw callback of a shot moby: draws it with its two colors and a size taken from the moby's
   scale times 90. */
void func_L01_0044DC30(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    func_L01_0044D2B8(moby + 0x10, (*(s32 *)((u8 *)(vars) + 0x28)), (*(s32 *)((u8 *)(vars) + 0x2C)), moby, (*(f32 *)((u8 *)(moby) + 0x70)) * 90.0f);
}
