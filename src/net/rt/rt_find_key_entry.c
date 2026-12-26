/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct RtKeyEntryMatch { char _p0[4]; struct RtKeyEntryMatch *next; u32 address; } RtKeyEntryMatch;
typedef struct { char _p0[8]; RtKeyEntryMatch *head; } RtKeyEntryOwner;
/* Returns the entry of list `list` whose address matches key (low 29 bits), or NULL. */
RtKeyEntryMatch *rt_find_key_entry(RtKeyEntryOwner *list, u32 address) {
    RtKeyEntryMatch *entry = 0;
    address &= 0x1FFFFFFF;
    if (list != 0) {
        entry = list->head;
    }
    while (entry != 0 && entry->address != address) {
        entry = entry->next;
    }
    return entry;
}
