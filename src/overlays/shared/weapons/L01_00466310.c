/* cflags: -G0 */
#include "common.h"
#include "names/level_01.h"

extern void func_L00_005BADE8(void *, void *, s32, void *, f32);
extern u8 draw_camera[];
extern u8 D_003A96F0[];

/* Draws the weapon's two ribbon records at vars+0x60. */
void func_L01_00466310(u8 *moby) {
    func_L00_005BADE8(draw_camera, *(u8 **)(moby + 0xAC) + 0x60, 2, D_003A96F0, 1.0f);
}
