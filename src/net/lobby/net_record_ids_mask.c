/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct RecordEntry {
    u16 id;
    u8 pad2[6];
} RecordEntry;

typedef struct RecordList {
    RecordEntry *entries;
    u16 f4;
    u16 count;
} RecordList;

/* Returns a mask of the ids of all the records. */
s32 net_record_ids_mask(RecordList *list)
{
    s32 mask = 0;
    s32 i;

    for (i = 0; i < list->count; i++) {
        mask |= 1 << list->entries[i].id;
    }
    return mask;
}
