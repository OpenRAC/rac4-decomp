#include "common.h"
#include "names/game.h"

typedef struct UiAnim {
    f32 blend, x, y, width, height, delta_x, delta_y, delta_width, delta_height;
} UiAnim;

/* Evaluate the four components, optionally including their velocity. */
void ui_anim_get_rect(UiAnim *anim, f32 *x, f32 *y, f32 *width, f32 *height, s32 target_only)
{
    *x = anim->x;
    *y = anim->y;
    *width = anim->width;
    *height = anim->height;
    if (!target_only) {
        f32 t = anim->blend;
        if (t != 0.0f) {
            *x += anim->delta_x * t;
            *y += anim->delta_y * anim->blend;
            *width += anim->delta_width * anim->blend;
            *height += anim->delta_height * anim->blend;
        }
    }
}
