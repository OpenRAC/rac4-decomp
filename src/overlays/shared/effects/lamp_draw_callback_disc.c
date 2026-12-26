/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));
extern u8 draw_camera[];
extern s32 func_L00_005BC248(u8 *, s32, f32, f32);
extern void lamp_draw_disc(void *, f32);
/* Draws the lamp's disc, faded by the value at pvars+8, when func_L00_005BC248 does not return
   -1 for a sphere at the lamp's position. */
void lamp_draw_callback_disc(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (vars != 0 && func_L00_005BC248(draw_camera, (s32)(vars + 0x20), (f32)*(s16 *)(moby + 0x32), (f32)*(f32 *)(vars + 0xC) * 2.0f) != -1) {
        lamp_draw_disc(moby, *(f32 *)(vars + 8));
    }
}
