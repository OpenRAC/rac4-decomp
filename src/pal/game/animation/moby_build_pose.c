#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s16 base;
    s16 length;
    u8 pad4[4];
} Block;

typedef struct {
    u8 pad0[6];
    u8 first;
    u8 count;
} Range;

typedef struct {
    u8 pad0[0x1C];
    Range *range;
} Model;

typedef struct Part {
    Model *model;
    f32 frame;
    u8 pad8[6];
    s16 block;
    struct Part *next;
    u8 pad14;
    u8 flags;
    u8 slot0;
    u8 slot1;
    f32 blend;
} Part;

typedef struct {
    u8 pad0[8];
    u8 count;
    u8 pad9[0xF];
    void *data;
    s32 *table;
} Resource;

typedef struct {
    u8 pad0[0x24];
    Resource *resource;
    u8 pad28[0x18];
    void *descriptor;
    f32 frame;
    u8 pad48[6];
    s16 block;
    Part *parts;
    u8 pad54;
    u8 flags;
    u8 pad56[6];
    void *extra;
} Moby;

extern Block anim_cache_blocks[];
extern u8 anim_pose_cache[];
extern void dma_to_spr(const void *, s32, s32);
extern void dma_to_spr_sync(void);
extern void anim_build_scale_matrices(s32);
extern void func_0046F180(void *, s32);
extern void anim_pose_key_frames(const void *, f32);
extern void anim_select_joints(s32, s32, s32, s32);
extern void anim_blend_packed_rotations(void *, s32, f32);
extern void anim_pose_layer(u8 *, f32, f32);
extern void anim_apply_joint_modifiers(void *);
extern void dma_from_spr(s32, s32, s32);
extern void dma_from_spr_sync(void);

/* Computes a moby's joint pose from its animation, blend layers and joint modifiers, and
   transfers it to target unless target is scratchpad. */
void moby_build_pose(Moby *moby, s32 target)
{
    Resource *resource = moby->resource;
    Part *part;
    Block *block;
    Range *range;

    if (resource->count == 0)
        return;
    dma_to_spr(resource->data, resource->count, 0x2000);
    dma_to_spr_sync();
    anim_build_scale_matrices(resource->count);
    if (moby->flags & 4) {
        Block *head = &anim_cache_blocks[moby->block];

        func_0046F180(anim_pose_cache + head->base * 32, head->length);
    } else {
        anim_pose_key_frames(moby->descriptor, moby->frame);
    }
    for (part = moby->parts; part != 0; part = part->next) {
        range = part->model->range;
        if (part->slot0 == 0xFF) {
            anim_select_joints(range->first, range->count, 0, 0);
        } else if (part->slot1 == 0xFF) {
            anim_select_joints(range->first, range->count, resource->table[part->slot0 + 1], 0);
        } else {
            anim_select_joints(range->first, range->count, resource->table[part->slot0 + 1],
                          resource->table[part->slot1 + 1]);
        }
        if (part->flags & 4) {
            block = &anim_cache_blocks[part->block];
            anim_blend_packed_rotations(anim_pose_cache + block->base * 32, block->length, part->blend);
        } else {
            anim_pose_layer((u8 *)part->model, part->frame, part->blend);
        }
    }
    if (moby->extra != 0)
        anim_apply_joint_modifiers(moby->extra);
    if (target != 0x70000000) {
        dma_from_spr(target, resource->count * 4, 0);
        dma_from_spr_sync();
    }
}
