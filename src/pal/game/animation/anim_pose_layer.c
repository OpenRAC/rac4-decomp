#include "common.h"
#include "names/pal/game.h"

extern void dma_to_spr(void *, s32, s32);
extern void dma_to_spr_sync(void);
extern void anim_blend_over_pose(f32, f32);

/* Loads the two key frames around time frame of a layer's animation and blends them over the current
   pose with an eased weight from u. */
void anim_pose_layer(u8 *anim, f32 frame, f32 weight)
{
    s32 i;
    f32 frac;
    s32 next;
    u8 *base;
    s32 count;
    s32 off;
    u8 *a;
    u8 *b;

    i = (s32)frame;
    frac = frame - (f32)i;
    next = i + 1;
    base = *(u8 **)(anim + 0x1C);
    off = base[1];
    count = base[2];
    if (next == anim[0x10]) {
        next = 0;
    }
    a = base + (off + i * count) * 16;
    b = base + (next * count + off) * 16;
    if (off != 0) {
        dma_to_spr(base, off, 0x2000);
        dma_to_spr_sync();
    }
    if (count != 0) {
        dma_to_spr(a, count, 0x3000);
        dma_to_spr_sync();
        dma_to_spr(b, count, 0x3800);
        dma_to_spr_sync();
    }
    anim_blend_over_pose(frac, weight * weight * (3.0f - (weight + weight)));
}
