#include "common.h"
#include "names/game.h"

typedef struct UiRectAnim {
    f32 blend, delta_x, delta_y, delta_width, delta_height, x, y, width, height;
} UiRectAnim;
/* Gives an animated rectangle new values: with deltas, stores the change from the previous ones
   and sets the blend factor to 1; without, zeroes both. */
void ui_rect_anim_set_target(UiRectAnim *anim, s32 animate, f32 x, f32 y, f32 width, f32 height)
{
    if (animate) {
        anim->delta_x = x - anim->x;
        anim->delta_y = y - anim->y;
        anim->delta_width = width - anim->width;
        anim->delta_height = height - anim->height;
        anim->blend = 1.0f;
    } else {
        anim->delta_x = 0;
        anim->delta_y = 0;
        anim->delta_width = 0;
        anim->delta_height = 0;
        anim->blend = 0;
    }
    anim->x = x;
    anim->y = y;
    anim->width = width;
    anim->height = height;
}
