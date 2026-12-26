/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct PoolRecordView { void *p; s32 n; } PoolRecordView;
typedef struct TrackedPoolEntry { void *h; s32 n; void *fn; } TrackedPoolEntry;
typedef struct RecordPool { u32 n; s32 pad; TrackedPoolEntry *e; } RecordPool;

/* Finds the pool record that tracks pointer a1.
 * Parameters: a0 is the pool (count at +0, records at +8), a1 the buffer. Returns the record, or 0 when a1 is null or not tracked. */
PoolRecordView *pool_find_record(void *pool, void *buf)
{
    RecordPool *list = pool;
    u32 remaining;
    TrackedPoolEntry *entry;

    if (buf == 0) {
        return 0;
    }
    remaining = list->n;
    entry = list->e;
    while (remaining-- > 0) {
        if (entry->h == buf) {
            return (PoolRecordView *)entry;
        }
        entry++;
    }
    return 0;
}
