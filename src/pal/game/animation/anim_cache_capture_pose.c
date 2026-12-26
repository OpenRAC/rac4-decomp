#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct Block {
    u16 base;
    s16 length;
    u8 used, next, pad[2];
} Block;
typedef struct Instance {
    const void *descriptor;
    f32 frame;
    u8 pad8[6];
    u16 block;
    u8 pad10[5], flags;
} Instance;
typedef struct Resource {
    u8 pad0[8], count, pad9[15];
    const void *data;
} Resource;
extern s32 anim_cache_free_list_head, anim_cache_used_list_head;
extern Block anim_cache_blocks[];
extern u8 anim_pose_cache[];
extern void dma_to_spr(const void *, s32, s32);
extern void dma_to_spr_sync(void);
extern void anim_build_scale_matrices(s32);
extern void anim_pose_key_frames(const void *, f32);
extern void anim_pack_joint_matrices(void *, s32);
/* Stores the layer's current pose in the pose cache and points the layer at it, when a large
   enough block exists. */
void anim_cache_capture_pose(Instance *instance, Resource *resource)
{
    s32 previous = anim_cache_free_list_head;
    s32 index, count = resource->count;
    Block *record, *other;
    if (previous == 0xFF)
        return;
    index = anim_cache_used_list_head;
    if (index == 0xFF)
        return;
    record = (Block *)((u32)anim_cache_blocks + (u32)index * 8);
    while (record->used || record->length < count) {
        index = record->next;
        if (index == 0xFF)
            return;
        record = (Block *)((u32)anim_cache_blocks + (u32)index * 8);
    }
    if (index == 0xFF)
        return;
    if (count < (s16)(u16)record->length) {
        other = (Block *)((u32)anim_cache_blocks + (u32)previous * 8);
        anim_cache_free_list_head = other->next;
        other->next = record->next;
        record->next = previous;
        other->used = 0;
        other->base = record->base + count;
        other->length = (u16)record->length - count;
    }
    record->length = count;
    record->used = 1;
    dma_to_spr(resource->data, count, 0x2000);
    dma_to_spr_sync();
    anim_build_scale_matrices(count);
    anim_pose_key_frames(instance->descriptor, instance->frame);
    anim_pack_joint_matrices((void *)((u32)anim_pose_cache + (u32)(s32)(s16)record->base * 32), count);
    instance->block = index;
    instance->flags |= 4;
}
