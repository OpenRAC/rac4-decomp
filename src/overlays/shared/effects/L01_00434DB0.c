#include "common.h"
#include "names/levels.h"
s32 moby_draw_front_glow(void *, f32);             /* extern */
s32 func_L01_00435AC0();                        /* extern */

/* Runs the glow draw func_L01_00435AC0, then draws the front glow of the moby with a strength
   that falls from 1 to 0 as the data count at +0x14 goes from 90 to 100. */
void func_L01_00434DB0(void *moby) {
    f32 fade;

    fade = 1.0f - ((f32) ((*(s32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x14)) - 0x5A) / 10.0f);
    func_L01_00435AC0();
    moby_draw_front_glow(moby, fade);
}
