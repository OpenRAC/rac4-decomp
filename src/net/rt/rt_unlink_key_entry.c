/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Node { struct Node *f0, *f4; } Node;
typedef struct { char _p0[8]; Node *f8, *fC; } List;
/* Unlinks entry `entry` from list `list` without freeing it. */
void rt_unlink_key_entry(List *list, Node *entry) {
    if (list == 0 || entry == 0) {
        return;
    }
    if (entry->f4 != 0) {
        entry->f4->f0 = entry->f0;
    } else {
        list->fC = entry->f0;
    }
    if (entry->f0 != 0) {
        entry->f0->f4 = entry->f4;
    } else {
        list->f8 = entry->f4;
    }
}
