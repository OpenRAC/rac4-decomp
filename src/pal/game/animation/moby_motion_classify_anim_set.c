#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 key0, key1, pad2, key3, key4, key5, key6, key7;
    u8 pad8[4];
    f32 distance;
    f32 weight;
} Item;

typedef struct {
    u8 pad0[4];
    Item *item;
} Link;

typedef struct {
    u8 pad0[0x18];
    Link *link;
} Entry;

typedef struct {
    u8 pad0[0xC];
    u8 count;
    u8 padD[0x3B];
    Entry *entries[64];
} Resource;

typedef struct {
    u8 pad0[0x24];
    Resource *resource;
} Object;

/* Classify up to 64 entries and mark the nearest fallback when no weight is set. */
void moby_motion_classify_anim_set(Object *object, u64 *masks)
{
    s32 weighted = 0;
    s32 best = -1;
    f32 nearest = 100000.0f;
    u64 i;

    for (i = 0; i < object->resource->count; i++) {
        u64 first = 1;
        u64 *base100 = masks + 0x100 / 8;
        u64 *base138 = masks + 0x138 / 8;
        u64 *base160 = masks + 0x160 / 8;
        u64 *base178 = masks + 0x178 / 8;
        u64 *base198 = masks + 0x198 / 8;
        u64 *base2A0 = masks + 0x2A0 / 8;
        Item *item = object->resource->entries[(s32)i]->link->item;
        if (item != NULL) {
            u64 bit;
            if (item->weight != 0.0f) {
                weighted = 1;
            }
            if (!item->key4 && item->distance > 0.0f && item->distance < nearest) {
                nearest = item->distance;
                best = (s32)i;
            }
            bit = first << (s32)i;
            *(u64 *)((u32)masks + ((u32)item->key5 << 3)) |= bit;
            *(u64 *)((u32)base100 + ((u32)item->key6 << 3)) |= bit;
            *(u64 *)((u32)base138 + ((u32)item->key0 << 3)) |= bit;
            *(u64 *)((u32)base160 + ((u32)item->key3 << 3)) |= bit;
            *(u64 *)((u32)base178 + ((u32)item->key4 << 3)) |= bit;
            *(u64 *)((u32)base198 + ((u32)item->key7 << 3)) |= bit;
            *(u64 *)((u32)base2A0 + ((u32)item->key1 << 3)) |= bit;
        }
    }
    if (!weighted && best != -1) {
        masks[0x160 / 8] |= (u64)1 << best;
    }
}
