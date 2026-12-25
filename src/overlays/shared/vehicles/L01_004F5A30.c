#include "common.h"
extern void func_L01_00593D50(void *, f32, f32, f32);
/* Calls the same routine with a range of 32 on the driver, the walker and each of its four leg
   mobys that has a positive ground height, probably to place their shadows. */
void func_L01_004F5A30(u8 *moby, u8 *vars) {
    s32 i;
    f32 *ground;
    void **leg;
    if (*(f32 *)(vars + 0x14) > 0.0f) {
        func_L01_00593D50(*(void **)(moby + 0xB8), 32.0f, *(f32 *)(vars + 0x14), 2.0f);
        func_L01_00593D50(moby, 32.0f, *(f32 *)(vars + 0x14), 2.0f);
    }
    ground = (f32 *)(vars + 0x2B4);
    leg = (void **)(vars + 0xD0);
    for (i = 3; i >= 0; i--) {
        if (*leg != 0 && *ground > 0.0f) {
            func_L01_00593D50(*leg, 32.0f, *ground, 2.0f);
        }
        leg++;
        ground++;
    }
}
