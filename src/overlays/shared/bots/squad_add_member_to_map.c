/* cflags: -ffast-math */
#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_005A16E8(void *);
extern s32 tactical_query_add_shape(s32 arg0, void *arg1);
extern s32 tactical_shape_set_circle(void *o, f32 x, f32 y, f32 z);
extern s32 tactical_paint_shape_short[];

/* If the member has a record from func_005A16E8, adds a circle at its position (radius capped at
   8) to the map at `tactical_paint_shape_short` and applies it to the squad's running map request. */
void squad_add_member_to_map(void *squad, void *moby)
{
    u8 *record;
    f32 radius;
    vu0_q position;

    record = func_005A16E8(moby);
    if (record != 0) {
        radius = *(f32 *)(record + 0x34);
        position = *(vu0_q *)((u8 *)moby + 0x10);
        tactical_shape_set_circle(tactical_paint_shape_short, vec_x(position), vec_y(position), radius < 8.0f ? radius : 8.0f);
        tactical_query_add_shape(*(s32 *)((u8 *)squad + 0x3F8), tactical_paint_shape_short);
    }
}
