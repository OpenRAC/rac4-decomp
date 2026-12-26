#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *level_areas;
extern s32 level_splines[];
extern u8 draw_camera;
extern s32 effect_sphere_is_visible(u8 *, s32, f32, f32);
extern void area_fx_draw(u8 *, s32, vu0_q);

/* Walks the point list the object's state selects and, for each listed point that is in view, emits it with its listed value. */
void area_fx_draw_visible_outlines(u8 *obj) {
    u8 *state = *(u8 **)(obj + 0xAC);
    s32 index = *(s32 *)(state + 0x200);
    u8 *list;
    s32 i;

    if (index != -1) {
        list = level_areas + (index * 0x30 + 0x20);
        for (i = 0; i < *(s16 *)(list + 0x10) && i < 0x20; i++) {
            if ((*(s32 **)(list + 0x1C))[i] >= 0) {
                if (effect_sphere_is_visible(&draw_camera, (s32)(state + i * 0x10), 256.0f, vu0_lane_w(*(vu0_q *)(state + i * 0x10))) != -1) {
                    area_fx_draw(obj, level_splines[(*(s32 **)(list + 0x1C))[i]], *(vu0_q *)(state + i * 0x10));
                }
            }
        }
    }
}
