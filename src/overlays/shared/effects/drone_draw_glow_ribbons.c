/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 draw_camera;
extern u8 D_003AB1A0[];
extern void ribbon_draw(void *, u8 *, s32, u8 *, f32);

/* Draws the drone's six glow ribbons, faded by the charge count at pvars +0x8A8 over 15. */
void drone_draw_glow_ribbons(u8 *moby) {
    u8 *s0 = D_003AB1A0;
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 strength = (f32)*(s32 *)(vars + 0x8A8) / 15.0f;

    ribbon_draw(&draw_camera, vars + 0x5A0, 2, s0, strength);
    ribbon_draw(&draw_camera, vars + 0x620, 2, s0, strength);
    ribbon_draw(&draw_camera, vars + 0x6A0, 2, s0, strength);
    ribbon_draw(&draw_camera, vars + 0x720, 2, s0, strength);
    ribbon_draw(&draw_camera, vars + 0x7A0, 2, s0, strength);
    ribbon_draw(&draw_camera, vars + 0x820, 2, s0, strength);
}
