#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 draw_camera;
extern f32 D_003A6910[];
extern void func_L01_0055A620(void *, void *, s32);
extern void trail_draw(void *, void *);

/* Draws the trail of a flail moby unless it is hidden: uses more trail segments in state 2 and
   sizes the trail from the weapon's current size. */
void func_L01_0044EBF8(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if ((*(u16 *)((u8 *)moby + 0x34) & 1) == 0 && *((u8 *)moby + 0x23) != 0) {
        if (*((u8 *)moby + 0x20) == 2) {
            func_L01_0055A620(&draw_camera, vars + 0x380, 0x2D);
        } else {
            func_L01_0055A620(&draw_camera, vars + 0x380, 0x14);
        }
        D_003A6910[5] = *(f32 *)(vars + 0x340) * 0.3f;
        D_003A6910[7] = *(f32 *)(vars + 0x340) * 0.1f;
        trail_draw(&draw_camera, vars + 0x380);
    }
}
