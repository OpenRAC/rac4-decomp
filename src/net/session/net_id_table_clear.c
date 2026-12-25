/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct IdTable IdTable;
struct IdTable {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 dme_heap_free(void *);

/* Releases the entry array of an id table and resets its counts. */
void net_id_table_clear(IdTable *table) {
    if (table == NULL) {
        return;
    }
    if (table->f8 != 0) {
        dme_heap_free((char *)table + 0x8);
        table->f0 = 0;
    } else {
        table->f0 = 0;
    }
    table->f4 = 0;
    table->f8 = 0;
}
