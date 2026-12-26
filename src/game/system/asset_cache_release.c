/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct AssetCacheEntry AssetCacheEntry;
struct AssetCacheEntry {
    s32 buffer;
    s32 unpacker;
    s32 ref_count;
    s32 fC;
    s32 file;
};

s32 asset_buffer_free(s32);
s32 image_unpacker_set_buffers(s32, s32, s32);

/* Drops a reference to a cache entry and, at zero, resets its object and frees its buffer. */
void asset_cache_release(AssetCacheEntry *entry) {
    s32 references;

    references = entry->ref_count - 1;
    entry->ref_count = references;
    if (references == 0) {
        image_unpacker_set_buffers(entry->unpacker, 0, 0);
        entry->file = 0;
        entry->fC = 0;
        asset_buffer_free(entry->buffer);
        entry->buffer = 0;
    }
}
