#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void ribbon_draw(f32, void *, void *, s32, s32);
extern s32 draw_camera;

/* Draws the four ribbons of a beam moby, one for each of its four strand records. */
void tether_beam_draw(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 *styles = (s32 *)(vars + 0x34);
    u8 *spots = vars + 0x60;
    s32 i = 3;
    do {
        s32 v = *styles;
        styles++;
        ribbon_draw(1.0f, &draw_camera, spots, 2, v);
        i--;
        spots += 0x80;
    } while (i >= 0);
}
