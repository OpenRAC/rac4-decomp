#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    short start, joint_capacity;
    unsigned char in_use, next;
    char pad[2];
} AnimCacheBlock;
typedef struct {
    s32 sequence;
    f32 frame;
    char pad8[6];
    s16 cache_block;
    char pad10[5];
    u8 flags;
} AnimLayer;
typedef struct {
    char pad0[8];
    u8 joint_count;
    char pad9[15];
    s32 joint_data;
} AnimResource;
extern AnimCacheBlock anim_cache_blocks[];
extern char anim_pose_cache[];
extern int anim_cache_free_list_head, anim_cache_used_list_head;
void dma_to_spr(s32, s32, s32);
void dma_to_spr_sync(void);
void anim_build_scale_matrices(s32);
void anim_pack_joint_matrices(void *, s32);
void anim_pose_key_frames(s32, f32);

/* Stores the layer's current pose in the pose cache and points the layer at it, when a large
   enough block exists. */
void anim_cache_capture_pose(AnimLayer *layer, AnimResource *resource)
{
    s32 free_index = anim_cache_free_list_head;
    s32 joint_count = resource->joint_count;
    s32 i;
    AnimCacheBlock *e;
    AnimCacheBlock *n;

    if (free_index == 255) return;
    for (i = anim_cache_used_list_head; i != 255; i = e->next) {
        e = &anim_cache_blocks[i];
        if (e->in_use == 0 && e->joint_capacity >= joint_count) break;
    }
    if (i == 255) return;
    if (joint_count < e->joint_capacity) {
        n = &anim_cache_blocks[free_index];
        anim_cache_free_list_head = n->next;
        n->next = e->next;
        e->next = free_index;
        n->in_use = 0;
        n->start = e->start + joint_count;
        n->joint_capacity = e->joint_capacity - joint_count;
    }
    e->joint_capacity = joint_count;
    e->in_use = 1;
    dma_to_spr(resource->joint_data, joint_count, 0x2000);
    dma_to_spr_sync();
    anim_build_scale_matrices(joint_count);
    anim_pose_key_frames(layer->sequence, layer->frame);
    anim_pack_joint_matrices(anim_pose_cache + e->start * 32, joint_count);
    layer->cache_block = i;
    layer->flags |= 4;
}
