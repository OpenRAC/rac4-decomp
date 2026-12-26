/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct PoolEntry {
    s32 state;
    u8 pad04[0x40];
    s32 field44;
    u8 pad48[0x2C];
    u32 index;
    u8 pad78[0x18];
} PoolEntry;

typedef struct EntryPool {
    u8 pad00[8];
    PoolEntry *entries;
    u8 pad0C[0x54];
    u32 count;
} EntryPool;

extern s32 net_connection_default_window[];
extern void *libc_memset(void *destination, s32 value, u32 count);

/* Initialize the first unused entry and return it, or return NULL if the pool is full. */
PoolEntry *net_endpoint_alloc_connection(EntryPool *pool)
{
    u32 index = 0;
    u32 count = pool->count;
    PoolEntry *entry = pool->entries;

    if (count != 0) {
        do {
            if (entry->state == 0) {
                libc_memset(entry, 0, sizeof(*entry));
                entry->index = index;
                entry->field44 = net_connection_default_window[0];
                return entry;
            }
            index++;
            entry++;
        } while (index < count);
    }
    return NULL;
}
