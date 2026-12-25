#include "common.h"
#include "names/game.h"

typedef struct Q {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
    u8 f24;
    char _p25[3];
    f32 f28;
    s32 f2C;
} Q;
extern f32 ui_value_approach(void *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern void func_004A0D78(Q *, f32 *, f32 *, f32 *, f32 *, s32);

/* Advances a widget's fade and movement, updates its element, and returns whether anything
   changed (undefined if not). */
s32 func_004A0E20(Q *anim) {
    s32 changed;
    f32 sp0, sp4, sp8, spC;
    s32 active;
    if (anim->f24 == 0 && anim->f28 == 0.0f) {
        return 0;
    }
    if (ui_value_approach(&anim->f28, anim->f24) != 0.0f) {
        gui_element_set_visible(anim->f2C, anim->f28 != 0.0f);
        changed = 1;
    }
    if (ui_value_approach(anim, 0) != 0.0f) {
        if (anim->f2C != 0) {
            func_004A0D78(anim, &sp0, &sp4, &sp8, &spC, 0);
            gui_element_set_position(anim->f2C, sp0, sp4);
            gui_element_set_size(anim->f2C, sp8, spC);
        }
        changed = 1;
    }
    active = 0;
    if (anim->f24 != 0 || anim->f28 != 0.0f) active = 1;
    if ((u8)active == 0) {
        anim->f14 = 0.0f;
        anim->f18 = 0.0f;
        anim->f1C = 0.0f;
        anim->f20 = 0.0f;
        anim->f0 = 0.0f;
    }
    return changed;
}
