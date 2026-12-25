#include "common.h"
#include "names/levels.h"

extern s32 tactical_map_paint_circle(void *a, s32 b, f32 x, f32 y, f32 z, f32 w);
extern s32 tactical_map_paint_line(void *a, s32 b, f32 x, f32 y, f32 z, f32 w, f32 v, f32 u);

/* Paints a brush onto the tactical map over a shape: a circle or a thick line. Returns 1 for bad
   arguments and 0 for a shape kind it cannot paint. */
s32 tactical_map_paint(u8 *shape, u8 *brush, f32 height, s32 keep) {
    if (shape == 0) {
        return 1;
    }
    if ((u8)(shape[0x1C] - 1) >= 3) {
        return 1;
    }
    if (brush == 0) {
        return 1;
    }
    if (brush[0x11] >= 7) {
        return 1;
    }
    switch (shape[0x1C]) {
    case 1:
        return tactical_map_paint_circle(brush, keep, *(f32 *)(shape + 0), *(f32 *)(shape + 4), *(f32 *)(shape + 8), height);
    case 3:
        return tactical_map_paint_line(brush, keep, *(f32 *)(shape + 0), *(f32 *)(shape + 4), *(f32 *)(shape + 8), *(f32 *)(shape + 0xC), *(f32 *)(shape + 0x10), height);
    }
    return 0;
}
