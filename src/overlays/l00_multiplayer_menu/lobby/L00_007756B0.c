/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct EntryPool EntryPool;
struct EntryPool {
    char _p0[0x8];
    u32 capacity;
};

/* Returns the pool's entry at the index, or NULL when the index is out of range. */
void *func_L00_007756B0(EntryPool *pool, u32 index) {
    void *entry;

    entry = NULL;
    if (index < (u32) pool->capacity) {
        entry = (char *)pool + ((index * 0x24) + 0x10);
    }
    return entry;
}
