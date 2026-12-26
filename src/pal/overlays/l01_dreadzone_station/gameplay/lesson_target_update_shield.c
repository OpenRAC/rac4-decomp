/* cflags: -ffast-math */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void moby_start_anim_blend_pal(u8 *, s32, s32, f32, s32);
extern s32 rand_int(s32, s32);
extern s32 moby_get_action(u8 *);

/* Keeps the target's attached part (probably a shield) at its position and rotation, flickers
   the part's alpha and grows its scale up to 1.03 times the class scale. */
void lesson_target_update_shield(u8 *arg0) {
    u8 *state;
    u8 *child;
    u8 *second;
    u8 *anim;
    u8 *dest;
    u8 *model;
    u8 *other;
    u8 *base;
    u8 index;
    s32 jitter;
    s32 alpha;

    state = *(u8 **)(arg0 + 0xAC);
    child = *(u8 **)(state + 0x290);
    if (!child)
        return;
    *(vu0_q *)(child + 0x10) = *(vu0_q *)(arg0 + 0x10);
    second = *(u8 **)(state + 0x290);
    *(vu0_q *)(second + 0xF0) = *(vu0_q *)(arg0 + 0xF0);
    anim = *(u8 **)(state + 0x290);
    index = arg0[0x54];
    moby_start_anim_blend_pal(anim, *(s32 *)(*(u8 **)(anim + 0x24) + (index << 2) + 0x48), index, *(f32 *)(arg0 + 0x44), 0);
    jitter = rand_int(-9, 9);
    alpha = (s32)(arg0[0x23] * 0.3f) + jitter;
    alpha = alpha < 256 ? alpha : 255;
    dest = *(u8 **)(state + 0x290);
    dest[0x23] = -1 < alpha ? alpha : 0;
    *(f32 *)(state + 0x294) += 0.02f;
    if (moby_get_action(arg0) != 1 && arg0[0x20] != 4) {
        f32 scale = *(f32 *)(state + 0x294);
        *(f32 *)(state + 0x294) = scale < 1.03f ? scale : 1.03f;
    }
    model = *(u8 **)(arg0 + 0x24);
    other = *(u8 **)(state + 0x290);
    *(f32 *)(other + 0x70) = *(f32 *)(model + 0x24) * *(f32 *)(state + 0x294);
    base = *(u8 **)(arg0 + 0x24);
    *(f32 *)(arg0 + 0x70) = *(f32 *)(base + 0x24) * *(f32 *)(state + 0x294);
}
