/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct RtKeyEntryLink { struct RtKeyEntryLink *prev, *next; } RtKeyEntryLink;
typedef struct { char _p0[8]; RtKeyEntryLink *head, *tail; } RtKeyEntryList;
/* Unlinks entry `entry` from list `list` without freeing it. */
void rt_unlink_key_entry(RtKeyEntryList *list, RtKeyEntryLink *entry) {
    if (list == 0 || entry == 0) {
        return;
    }
    if (entry->next != 0) {
        entry->next->prev = entry->prev;
    } else {
        list->tail = entry->prev;
    }
    if (entry->prev != 0) {
        entry->prev->next = entry->next;
    } else {
        list->head = entry->next;
    }
}
