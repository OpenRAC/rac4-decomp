/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u8 draw_camera[];
extern s32 func_00452D98(u8 *, s32, f32, f32);
extern void lamp_draw_disc(void *, f32);
extern void lamp_draw_cone(void *, f32, f32);
/* When the lamp is in view, draws its full disc and the cone from the fraction at pvars+8 down
   to 0. */
void func_L01_004DA9C8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (vars != 0 && func_00452D98(draw_camera, (s32)(vars + 0x20), (f32)*(s16 *)(moby + 0x32), *(f32 *)(vars + 0xC) * 2.0f) != -1) {
        lamp_draw_disc(moby, 1.0f);
        lamp_draw_cone(moby, *(f32 *)(vars + 8), 0.0f);
    }
}
