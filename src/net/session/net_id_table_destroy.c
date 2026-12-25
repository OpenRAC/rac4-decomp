/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 dme_heap_free(s32 *);
s32 net_id_table_clear(s32);

/* Releases the id table in *table_ptr and clears the pointer. */
void net_id_table_destroy(s32 *table_ptr) {
    s32 table;

    table = *table_ptr;
    if (table != 0) {
        net_id_table_clear(table);
        dme_heap_free(table_ptr);
        *table_ptr = 0;
    }
}
