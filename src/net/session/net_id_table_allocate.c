/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u16 value;
    u16 used;
} Entry;

typedef struct {
    s32 f0;
    u32 count;
    s32 entries;
} NetIdTable;

extern s32 dme_heap_calloc(s32 *arg0, s64 arg1);
extern s32 dme_heap_free(s32 *);

/* Whether there was no memory for the entries of the table. */
static __inline__ s32 is_out_of_memory(NetIdTable *table) {
    return dme_heap_calloc(&table->entries, (u32)(table->count * 4)) != 0;
}

/* Allocates a table for a number of entries, rounded up to 16, and marks each one as free. */
s32 net_id_table_allocate(u32 count, NetIdTable *table) {
    u32 i;
    u32 n;

    if (table == 0) {
        return 0xDAC2;
    }
    table->count = ((count >> 4) << 4) + 0x10;
    dme_heap_free(&table->entries);
    if (is_out_of_memory(table)) {
        return 0xDAC4;
    }
    n = table->count;
    for (i = 0; i < n; i++) {
        ((Entry *)table->entries)[i].value = 0xFFFF;
    }
    return 0;
}
