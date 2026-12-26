#include "common.h"
#include "names/pal/game.h"

typedef struct UiAnim {
    f32 blend, x, y, width, height, delta_x, delta_y, delta_width, delta_height;
    u8 visible;
    char _p25[3];
    f32 fade;
    s32 element;
} UiAnim;
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(s32 handle, f32 a, f32 b);

/* Gives a widget a new rectangle. While it is visible and snap is 0 it keeps the old minus new
   difference to animate from; otherwise it moves the element at once. */
void ui_anim_set_rect(UiAnim *anim, f32 x, f32 y, f32 width, f32 height, s32 snap)
{
    s32 active;

    active = 0;
    if (anim->visible != 0 || anim->fade != 0.0f) active = 1;
    if ((u8)active == 0 || snap != 0) {
        anim->delta_x = 0.0f;
        anim->delta_y = 0.0f;
        anim->delta_width = 0.0f;
        anim->delta_height = 0.0f;
        gui_element_set_position(anim->element, x, y);
        gui_element_set_size(anim->element, width, height);
        anim->blend = 0.0f;
    } else {
        anim->delta_x = anim->x - x;
        anim->delta_y = anim->y - y;
        anim->delta_width = anim->width - width;
        anim->delta_height = anim->height - height;
        anim->blend = 1.0f;
    }
    anim->x = x;
    anim->y = y;
    anim->width = width;
    anim->height = height;
}
