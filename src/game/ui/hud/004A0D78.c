#include "common.h"

typedef struct Type1 {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
} Type1;

/* Evaluate the four components, optionally including their velocity. */
void func_004A0D78(Type1 *anim, f32 *x, f32 *y, f32 *width, f32 *height, s32 target_only)
{
    *x = anim->f4;
    *y = anim->f8;
    *width = anim->fC;
    *height = anim->f10;
    if (!target_only) {
        f32 t = anim->f0;
        if (t != 0.0f) {
            *x += anim->f14 * t;
            *y += anim->f18 * anim->f0;
            *width += anim->f1C * anim->f0;
            *height += anim->f20 * anim->f0;
        }
    }
}
