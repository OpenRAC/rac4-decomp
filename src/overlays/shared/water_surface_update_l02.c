#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, void *);
extern s32 func_L00_005E6058(void *, s32, s32);
extern void water_surface_init(void *object);
extern void water_surface_draw(void);
extern u8 *D_0021E6D8;
extern s32 water_surface_draw_callbacks;
extern u8 camera_eye_position_short[];
extern s32 D_2664C0[];

// Handle the linked object's state checks and queue the follow-up call.
void water_surface_update_l02(void *object) {
    s32 *linked = *(s32 **)((u8 *)object + 0xAC);
    u8 *state;
    if (linked[0x5C / 4] != -1 && func_L00_005E6058(camera_eye_position_short, linked[0x5C / 4], 0) == 0) return;
    state = D_0021E6D8;
    *(s16 *)(state + 0x3C6) = 3;
    if (*((u8 *)object + 0x20) == 0) water_surface_init(object);
    if (D_2664C0[0] != linked[0x50 / 4]) return;
    if (func_L00_005E6058(camera_eye_position_short, linked[0x54 / 4], 0) != 0) return;
    if (func_L00_005E6058(camera_eye_position_short, linked[0x58 / 4], 0) != 0) return;
    func_L00_005B0038(&water_surface_draw_callbacks, (void *)water_surface_draw, object);
}
