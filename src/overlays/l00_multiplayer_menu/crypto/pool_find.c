/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 key;
    s32 f4;
    s32 f8;
} Entry;

typedef struct {
    s32 count;
    s32 f4;
    Entry *records;
} Pool;

// Returns the first entry of the table whose key (word 0) equals key, or 0 (also for key 0).
s32 *pool_find(s32 pool, s32 block) {
    Pool *table = (Pool *)pool;
    s32 count;
    s32 previous_count;
    Entry *entry;

    if (block == 0) {
        return 0;
    }
    count = table->count;
    entry = table->records;
    for (; previous_count = count, count--, previous_count != 0; entry++) {
        if (entry->key == block) {
            return &entry->key;
        }
    }
    return 0;
}
