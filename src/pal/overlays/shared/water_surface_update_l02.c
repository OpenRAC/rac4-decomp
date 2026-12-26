#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

extern void callback_list_append_pal(void *, void *, void *);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void water_surface_init(void *object);
extern void water_surface_draw(void);
extern u8 *D_0021E758;
extern s32 water_surface_draw_callbacks;
extern u8 camera_eye_position[];
extern s32 D_002665C0[];

// Handle the linked object's state checks and queue the follow-up call.
void water_surface_update_l02(void *object) {
    s32 *linked = *(s32 **)((u8 *)object + 0xAC);
    u8 *state;
    if (linked[0x5C / 4] != -1 && cuboid_contains_point(camera_eye_position, linked[0x5C / 4], 0) == 0) return;
    state = D_0021E758;
    *(s16 *)(state + 0x3C6) = 2;
    if (*((u8 *)object + 0x20) == 0) water_surface_init(object);
    if (D_002665C0[0] != linked[0x50 / 4]) return;
    if (cuboid_contains_point(camera_eye_position, linked[0x54 / 4], 0) != 0) return;
    if (cuboid_contains_point(camera_eye_position, linked[0x58 / 4], 0) != 0) return;
    callback_list_append_pal(&water_surface_draw_callbacks, (void *)water_surface_draw, object);
}
