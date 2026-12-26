#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 zone_point_is_in_current_zone(vu0_q value);
extern void water_volume_init(void *, s32);
extern void water_volume_scroll_corners(void *, s32);
extern s32 effect_sphere_is_visible(f32, f32, void *, void *);
extern void water_volume_emit_glow_piece(void *);
extern s32 outline_is_solid(s32);
extern void textured_outline_draw(void);
extern void callback_list_append(void *, void (*)(void), void *);
extern s32 current_level;
extern s32 D_00222A90;
extern s32 draw_camera;
extern s32 D_00222A98;


/* Updates an object that is on screen: runs its two steps, draws its marker, and queues its
   callback on one of two lists. */
void water_volume_update(u8 *obj) {
    s32 data = *(s32 *)(obj + 0xAC);

    if (zone_point_is_in_current_zone(*(vu0_q *)(obj + 0x10)) != 0) {
        if (*(u8 *)(obj + 0x20) == 0) {
            water_volume_init(obj, data);
        }
        water_volume_scroll_corners(obj, data);
        if (effect_sphere_is_visible(256.0f, vu0_lane_w(*(vu0_q *)(data + 0x60)), &draw_camera, (void *)(data + 0x60)) != -1) {
            if (current_level == 4 || current_level == 0x18) {
                water_volume_emit_glow_piece(obj);
            }
            if (outline_is_solid(data) != 0) {
                callback_list_append(&D_00222A90, textured_outline_draw, obj);
            } else {
                callback_list_append(&D_00222A98, textured_outline_draw, obj);
            }
        }
    }
}
