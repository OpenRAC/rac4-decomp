#include "common.h"
#include "names/pal/game.h"
typedef struct {
    char pad[0x10];
    u8 frames;
    char gap[11];
    u8 *data;
} AnimData;
extern void dma_to_spr(const void *, s32, u32), dma_to_spr_sync(void), anim_blend_key_frames(f32);
/* Loads the two key frames around time frame of an animation into scratchpad and blends them,
   wrapping from the last frame to the first. */
void anim_pose_key_frames(AnimData *anim, f32 frame)
{
    s32 i = (s32)frame, j = i + 1;
    f32 blend = frame - i;
    u8 *d = anim->data;
    s32 size = d[2], head = d[1];
    u8 *first, *second;
    if (j == anim->frames)
        j = 0;
    i *= size;
    j *= size;
    first = d + (head + i) * 16;
    second = d + (j + head) * 16;
    if (head) {
        dma_to_spr(d, head, 0x2000);
        dma_to_spr_sync();
    }
    if (size) {
        dma_to_spr(first, size, 0x3000);
        dma_to_spr_sync();
        dma_to_spr(second, size, 0x3800);
        dma_to_spr_sync();
    }
    anim_blend_key_frames(blend);
}
