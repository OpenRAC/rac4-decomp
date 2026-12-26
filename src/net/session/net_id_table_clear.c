/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct NetIdTable NetIdTable;
struct NetIdTable {
    s32 f0;
    s32 f4;
    s32 entries;
};

s32 dme_heap_free(void *);

/* Releases the entry array of an id table and resets its counts. */
void net_id_table_clear(NetIdTable *table) {
    if (table == NULL) {
        return;
    }
    if (table->entries != 0) {
        dme_heap_free((char *)table + 0x8);
        table->f0 = 0;
    } else {
        table->f0 = 0;
    }
    table->f4 = 0;
    table->entries = 0;
}
