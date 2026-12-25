#include "common.h"
#include "names/game.h"

typedef struct UiAnim {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
    u8 f24;
    char _p25[3];
    f32 f28;
    s32 f2C;
} UiAnim;
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(s32 handle, f32 a, f32 b);

/* Gives a widget a new rectangle. While it is visible and snap is 0 it keeps the old minus new
   difference to animate from; otherwise it moves the element at once. */
void func_004A0C68(UiAnim *anim, f32 x, f32 y, f32 width, f32 height, s32 snap)
{
    s32 active;

    active = 0;
    if (anim->f24 != 0 || anim->f28 != 0.0f) active = 1;
    if ((u8)active == 0 || snap != 0) {
        anim->f14 = 0.0f;
        anim->f18 = 0.0f;
        anim->f1C = 0.0f;
        anim->f20 = 0.0f;
        gui_element_set_position(anim->f2C, x, y);
        gui_element_set_size(anim->f2C, width, height);
        anim->f0 = 0.0f;
    } else {
        anim->f14 = anim->f4 - x;
        anim->f18 = anim->f8 - y;
        anim->f1C = anim->fC - width;
        anim->f20 = anim->f10 - height;
        anim->f0 = 1.0f;
    }
    anim->f4 = x;
    anim->f8 = y;
    anim->fC = width;
    anim->f10 = height;
}
