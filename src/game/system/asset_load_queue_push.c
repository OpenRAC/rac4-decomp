#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 head;
    s32 tail;
    s32 count;
    s32 entries[8];
} AssetQueue;

extern void asset_load_start_next(void);
extern AssetQueue asset_load_queue_short;

/* Queue arg0 on the ring at `asset_load_queue_short` unless it is already queued, then advance the tail. */
void asset_load_queue_push(s32 arg0) {
    s32 i;

    for (i = asset_load_queue_short.head; i != asset_load_queue_short.tail; i++, i %= 8) {
        if (asset_load_queue_short.entries[i] == arg0) {
            return;
        }
    }
    asset_load_queue_short.entries[asset_load_queue_short.tail] = arg0;
    asset_load_queue_short.count++;
    asset_load_queue_short.tail = (asset_load_queue_short.tail + 1) % 8;
    asset_load_start_next();
}
