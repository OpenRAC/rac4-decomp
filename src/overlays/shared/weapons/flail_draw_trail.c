#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 draw_camera;
extern f32 flail_trail_style[];
extern void flail_trail_set_duration(void *, void *, s32);
extern void trail_draw(void *, void *);

/* Draws the trail of a flail moby unless it is hidden: uses more trail segments in state 2 and
   sizes the trail from the weapon's current size. */
void flail_draw_trail(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if ((*(u16 *)((u8 *)moby + 0x34) & 1) == 0 && *((u8 *)moby + 0x23) != 0) {
        if (*((u8 *)moby + 0x20) == 2) {
            flail_trail_set_duration(&draw_camera, vars + 0x380, 0x2D);
        } else {
            flail_trail_set_duration(&draw_camera, vars + 0x380, 0x14);
        }
        flail_trail_style[5] = *(f32 *)(vars + 0x340) * 0.3f;
        flail_trail_style[7] = *(f32 *)(vars + 0x340) * 0.1f;
        trail_draw(&draw_camera, vars + 0x380);
    }
}
