#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
extern s32 tactical_map_paint(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);
extern s32 tactical_shape_set_circle(void *o, f32 x, f32 y, f32 z);
extern u8 D_24AFA0[];
extern u8 tactical_paint_shape_short[];

/* Queued draw callback: marks the bot as drawn this frame, then paints a circle of radius 2.5 at
   its position on the tactical map. */
s32 combat_bot_tactical_map_paint(u8 *moby, s32 arg1) {
    vu0_q position;
    *(u8 *)(*(s32 *)(moby + 0xAC) + 0x482) = 1;
    position = *(vu0_q *)(moby + 0x10);
    tactical_shape_set_circle(tactical_paint_shape_short, vec_x(position), vec_y(position), 2.5f);
    do {
        return tactical_map_paint(tactical_paint_shape_short, D_24AFA0, *(f32 *)(moby + 0x18), arg1);
    } while (0);
}
