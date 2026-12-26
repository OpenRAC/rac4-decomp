#include "common.h"
#include "names/game.h"

typedef struct UiAnim {
    f32 blend, x, y, width, height, delta_x, delta_y, delta_width, delta_height;
    u8 visible;
    char _p25[3];
    f32 fade;
    s32 element;
} UiAnim;
extern f32 ui_value_approach(void *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern void ui_anim_get_rect(UiAnim *, f32 *, f32 *, f32 *, f32 *, s32);

/* Advances a widget's fade and movement, updates its element, and returns whether anything
   changed (undefined if not). */
s32 ui_anim_update(UiAnim *anim) {
    s32 changed;
    f32 sp0, sp4, sp8, spC;
    s32 active;
    if (anim->visible == 0 && anim->fade == 0.0f) {
        return 0;
    }
    if (ui_value_approach(&anim->fade, anim->visible) != 0.0f) {
        gui_element_set_visible(anim->element, anim->fade != 0.0f);
        changed = 1;
    }
    if (ui_value_approach(anim, 0) != 0.0f) {
        if (anim->element != 0) {
            ui_anim_get_rect(anim, &sp0, &sp4, &sp8, &spC, 0);
            gui_element_set_position(anim->element, sp0, sp4);
            gui_element_set_size(anim->element, sp8, spC);
        }
        changed = 1;
    }
    active = 0;
    if (anim->visible != 0 || anim->fade != 0.0f) active = 1;
    if ((u8)active == 0) {
        anim->delta_x = 0.0f;
        anim->delta_y = 0.0f;
        anim->delta_width = 0.0f;
        anim->delta_height = 0.0f;
        anim->blend = 0.0f;
    }
    return changed;
}
