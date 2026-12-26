#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 *p;
    s32 pad[4];
} AssetCacheEntry;

void asset_load_queue_push(AssetCacheEntry *);
extern AssetCacheEntry asset_cache_entries_short[];

/* Queues every cache entry whose buffer has a nonzero first byte. */
void asset_cache_queue_pending(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (asset_cache_entries_short[i].p != NULL && *asset_cache_entries_short[i].p != 0) {
            asset_load_queue_push(&asset_cache_entries_short[i]);
        }
    }
}
