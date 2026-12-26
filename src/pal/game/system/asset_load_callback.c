#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    void *f0;
    void *data;
} AssetBuffer;

typedef struct {
    AssetBuffer *item;
    void *unpacker;
} AssetCacheEntry;

typedef struct {
    s32 idx;
    s32 tail;
    s32 count;
    AssetCacheEntry *entries[8];
} AssetQueue;

extern void disc_read_cancel(void);
extern s32 image_unpacker_set_buffers_pal(void *, void *, s32);

extern AssetQueue asset_load_queue;

s32 asset_load_retry_count = 0;

/* Read completion callback for queued assets: mode 1 counts retries and calls `disc_read_cancel`
   after six; mode 0 marks the object ready, and every other mode than 1 moves to the next queue
   slot. */
void asset_load_callback(s32 arg0, s32 mode) {
    if (mode == 1) {
        if (++asset_load_retry_count >= 6) {
            asset_load_retry_count = 0;
            disc_read_cancel();
        }
        return;
    }
    if (mode == 0) {
        AssetCacheEntry *entry = asset_load_queue.entries[asset_load_queue.idx];
        AssetBuffer *item = entry->item;
        if (item != NULL) {
            image_unpacker_set_buffers_pal(entry->unpacker, item->data, 0);
        }
    }
    asset_load_retry_count = 0;
    asset_load_queue.idx = (asset_load_queue.idx + 1) % 8;
    *(s32 *)((u8 *)&asset_load_queue + 8) -= 1;
}
