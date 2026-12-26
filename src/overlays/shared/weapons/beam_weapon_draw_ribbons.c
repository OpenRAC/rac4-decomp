/* cflags: -G0 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005BADE8(void *, void *, s32, void *, f32);
extern u8 draw_camera[];
extern u8 beam_ribbon_params[];

/* Draws the weapon's two ribbon records at vars+0x60. */
void beam_weapon_draw_ribbons(u8 *moby) {
    func_L00_005BADE8(draw_camera, *(u8 **)(moby + 0xAC) + 0x60, 2, beam_ribbon_params, 1.0f);
}
