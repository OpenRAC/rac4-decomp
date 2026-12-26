#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct AssetBuffer {
    u8 pad0[4];
    s32 data;
} AssetBuffer;

typedef struct AssetFile {
    s32 sector;
    s32 sector_count;
} AssetFile;

typedef struct AssetEntry {
    AssetBuffer *buffer;
    s32 unpacker;
    s32 ref_count;
    s32 base_sector;
    AssetFile *file;
} AssetEntry;

typedef struct AssetQueue {
    s32 head;
    s32 tail;
    s32 count;
    AssetEntry *ring[8];
} AssetQueue;

extern void disc_read_wait(s32 repeat);
extern void disc_read_start(s32, s32, s32, s32, AssetFile *, void (*)(void), s32);
extern s32 disc_read_is_busy(void);
extern void asset_load_callback(void);
extern AssetQueue asset_load_queue;

/* If the disc is idle, skips empty slots at the head of the load queue and starts the read for
   the next asset. */
void asset_load_start_next(void) {
    AssetEntry *entry;

    if (asset_load_queue.head == asset_load_queue.tail) {
        return;
    }
    if (disc_read_is_busy() != 0) {
        return;
    }
    entry = asset_load_queue.ring[asset_load_queue.head];
    if (entry->buffer == 0) {
        asset_load_queue.count--;
        asset_load_queue.head = (asset_load_queue.head + 1) % 8;
        if (asset_load_queue.head == asset_load_queue.tail) {
            return;
        }
        entry = asset_load_queue.ring[asset_load_queue.head];
        while (entry->buffer == 0) {
            asset_load_queue.count--;
            asset_load_queue.head = (asset_load_queue.head + 1) % 8;
            if (asset_load_queue.head == asset_load_queue.tail) {
                return;
            }
            entry = asset_load_queue.ring[asset_load_queue.head];
        }
        if (asset_load_queue.head == asset_load_queue.tail) {
            return;
        }
    }
    disc_read_start(0, entry->buffer->data, entry->base_sector + entry->file->sector, entry->file->sector_count, entry->file, asset_load_callback, 0);
    disc_read_wait(1);
}
