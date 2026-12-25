#include "common.h"
#include "names/levels.h"
/* Makes a tactical shape a rectangle from the x bounds (x, y) and the y bounds (z, w). Returns
   1. */
s32 tactical_shape_set_rect(u8 *shape, f32 min_x, f32 max_x, f32 min_y, f32 max_y) {
    s32 count = 2;
    u8 *p = shape + 0x10;
    *(f32 *)(shape + 0) = min_x;
    *(f32 *)(shape + 4) = min_y;
    *(f32 *)(shape + 8) = max_x;
    *(f32 *)(shape + 0xC) = max_y;
    do {
        *(s32 *)p = 0;
        p += 4;
        count--;
    } while (count >= 0);
    shape[0x1C] = 2;
    return 1;
}
