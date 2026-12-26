#include "common.h"
#include "names/levels.h"
s32 tracer_shot_draw(void *, s32, s32, void *, f32); /* extern */

/* Draw callback of a shot moby: draws it with its two colors and a size taken from the moby's
   scale times 90. */
void tracer_shot_draw_callback(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    tracer_shot_draw(moby + 0x10, (*(s32 *)((u8 *)(vars) + 0x28)), (*(s32 *)((u8 *)(vars) + 0x2C)), moby, (*(f32 *)((u8 *)(moby) + 0x70)) * 90.0f);
}
