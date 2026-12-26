#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct Block Block;
typedef struct Object Object;
typedef struct Spec {
    s32 id;
    u32 sectors;
} Spec;
typedef struct Entry {
    Block *block;
    Object *object;
    s32 references, unknown;
    Spec *spec;
} Entry;
extern Entry asset_cache_entries[];
extern Block *asset_buffer_alloc(u32, s32);
extern s32 image_unpacker_set_buffers_pal(Object *, void *, s32);
extern void asset_load_queue_push(Entry *);
/* Returns the cache entry for an asset description, adding a reference. A new one takes a free
   entry and a buffer big enough for its sectors and is queued for loading; returns 0 when none
   is free. */
Entry *asset_cache_acquire(Spec *spec, s32 sector_base)
{
    Entry *free_entry = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (asset_cache_entries[i].spec == spec) {
            asset_cache_entries[i].references++;
            return &asset_cache_entries[i];
        }
        if (!asset_cache_entries[i].references && !free_entry)
            free_entry = &asset_cache_entries[i];
    }
    if (free_entry) {
        Block *b = asset_buffer_alloc(spec->sectors << 11, 1);
        if (b) {
            free_entry->references++;
            free_entry->unknown = sector_base;
            free_entry->spec = spec;
            image_unpacker_set_buffers_pal(free_entry->object, 0, 0);
            free_entry->block = b;
            asset_load_queue_push(free_entry);
        } else
            free_entry = 0;
    }
    return free_entry;
}
