#include "common.h"
#include "names/game.h"

typedef struct {
    s32 a, b, c;
} Entry;

typedef struct {
    s32 write;
    s32 read;
    s32 count;
    s32 fC;
    Entry entries[64];
} Ring;

/* Drops the oldest entry of a ring of 64; 0 when it is empty. */
s32 gui_event_queue_drop_oldest(Ring *ring) {
    if (ring->count == 0) {
        return 0;
    }
    ring->count--;
    ring->read = (ring->read + 1) % 64;
    ring->fC = ring->fC - 1 < 0 ? 0 : ring->fC - 1;
    return 1;
}
