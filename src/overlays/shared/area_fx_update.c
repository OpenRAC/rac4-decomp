#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));
extern void func_L00_005B0038(void *, void *, s32);
extern void area_fx_init(void *, s32);
extern void area_fx_scroll_corners(void *, s32);
extern s32 area_fx_wants_outline_draw(s32);
extern s32 zone_point_is_in_current_zone(u128 value);
extern void area_fx_draw_visible_outlines();
extern s32 multiplayer_match_mode;
extern s32 D_00222A90;
extern s32 D_00222A98;

// Update an object: when active, run its two steps and queue a callback on one of two lists.
void area_fx_update(unsigned char *obj) {
    s32 s1 = *(s32 *)(obj + 0xAC);
    if (multiplayer_match_mode == 1 || zone_point_is_in_current_zone(*(u128 *)(obj + 0x10)) != 0) {
        if (*(u8 *)(obj + 0x20) == 0) {
            area_fx_init(obj, s1);
        }
        area_fx_scroll_corners(obj, s1);
        if (area_fx_wants_outline_draw(s1) != 0) {
            func_L00_005B0038(&D_00222A90, area_fx_draw_visible_outlines, (s32)obj);
            return;
        }
        func_L00_005B0038(&D_00222A98, area_fx_draw_visible_outlines, (s32)obj);
    }
}
