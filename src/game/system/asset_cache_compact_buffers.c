#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct AssetBuffer {
    u8 pad0[4];
    s32 data;
    u8 pad8[4];
    u8 fC;
} AssetBuffer;

typedef struct ImageUnpacker ImageUnpacker;

typedef struct ImageUnpackerVtable {
    u8 pad0[0x18];
    s32 (*f18)(ImageUnpacker *);
} ImageUnpackerVtable;

struct ImageUnpacker {
    u8 pad0[4];
    ImageUnpackerVtable *vtable;
};

typedef struct AssetFile {
    u8 pad0[4];
    s32 sector_count;
} AssetFile;

typedef struct AssetCacheEntry {
    AssetBuffer *buffer;
    ImageUnpacker *unpacker;
    s32 ref_count;
    s32 fC;
    AssetFile *file;
} AssetCacheEntry;

extern void copy_aligned(void *, const void *, u32);
extern AssetBuffer *asset_buffer_alloc(s32, s32);
extern void asset_buffer_free(AssetBuffer *arg0);
extern s32 image_unpacker_set_buffers(ImageUnpacker *arg0, s32 arg1, s32 arg2);
extern AssetCacheEntry asset_cache_entries[];

/* Move each active entry's buffer into a newly allocated one and rebind it. */
void asset_cache_compact_buffers(void) {
    s32 i;
    AssetCacheEntry *e;
    AssetBuffer *old;
    AssetBuffer *buf;

    for (i = 0; i < 32; i++) {
        e = &asset_cache_entries[i];
        old = e->buffer;
        if (e->ref_count != 0 && old->fC != 0) {
            buf = asset_buffer_alloc(e->file->sector_count << 11, 0);
            if (buf != 0) {
                copy_aligned((void *)buf->data, (void *)old->data, e->file->sector_count << 11);
                e->buffer = buf;
                if (e->unpacker->vtable->f18(e->unpacker) != 0) {
                    image_unpacker_set_buffers(e->unpacker, buf->data, 0);
                }
            } else {
                image_unpacker_set_buffers(e->unpacker, 0, 0);
            }
            asset_buffer_free(old);
        }
    }
}
