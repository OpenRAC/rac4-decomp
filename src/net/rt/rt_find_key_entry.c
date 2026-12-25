/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct Node { char _p0[4]; struct Node *f4; u32 f8; } Node;
typedef struct { char _p0[8]; Node *f8; } List;
/* Returns the entry of list `list` whose address matches key (low 29 bits), or NULL. */
Node *rt_find_key_entry(List *list, u32 address) {
    Node *entry = 0;
    address &= 0x1FFFFFFF;
    if (list != 0) {
        entry = list->f8;
    }
    while (entry != 0 && entry->f8 != address) {
        entry = entry->f4;
    }
    return entry;
}
