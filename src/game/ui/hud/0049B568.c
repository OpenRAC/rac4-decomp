#include "common.h"

typedef struct Type1 {
    f32 f0, f4, f8, fC, f10, f14, f18, f1C, f20;
} Type1;
/* Gives an animated rectangle new values: with deltas, stores the change from the previous ones
   and sets the blend factor to 1; without, zeroes both. */
void func_0049B568(Type1 *anim, s32 animate, f32 x, f32 y, f32 width, f32 height)
{
    if (animate) {
        anim->f4 = x - anim->f14;
        anim->f8 = y - anim->f18;
        anim->fC = width - anim->f1C;
        anim->f10 = height - anim->f20;
        anim->f0 = 1.0f;
    } else {
        anim->f4 = 0;
        anim->f8 = 0;
        anim->fC = 0;
        anim->f10 = 0;
        anim->f0 = 0;
    }
    anim->f14 = x;
    anim->f18 = y;
    anim->f1C = width;
    anim->f20 = height;
}
