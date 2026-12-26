#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 unused, key;
} Key;
typedef struct {
    Key *key;
    void *object;
    u8 rest[12];
} Entry;
extern Entry asset_cache_entries[];
extern s32 image_unpacker_set_buffers(void *, void *, void *);
extern void asset_load_queue_push(Entry *);
/* Finds the cache entry whose buffer has the given word at offset 4, resets its object and
   queues it again. */
void asset_cache_reload(s32 key)
{
    Entry *entry = asset_cache_entries;
    Entry *end = (Entry *)((u32)entry + 0x280);
    for (; (s32)entry < (s32)end; entry++) {
        if (entry->key && entry->key->key == key) {
            image_unpacker_set_buffers(entry->object, NULL, NULL);
            asset_load_queue_push(entry);
            break;
        }
    }
}
