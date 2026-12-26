/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));
extern u8 draw_camera[];
extern s32 func_004D4480(u8 *, s32, f32, f32);
extern void light_disc_draw(void *, f32);
/* Draws the drop beam's disc with the current timer value as fade, when its sphere is visible. */
void drop_beam_draw_charge(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (vars != 0 && func_004D4480(draw_camera, (s32)(vars + 0x20), (f32)*(s16 *)(moby + 0x32), (f32)*(f32 *)(vars + 0x4) * 2.0f) != -1) {
        light_disc_draw(moby, *(f32 *)(vars + 0));
    }
}
