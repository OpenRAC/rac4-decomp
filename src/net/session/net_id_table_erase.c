/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct { u16 a; u16 b; } IdEntry;
typedef struct { s32 n; s32 f4; u32 tab; } NetIdTable;
extern void net_id_table_clear(NetIdTable *);
/* Empties the entry at index `index` (id 0xFFFF) and releases the table storage when no entries
   remain. */
void net_id_table_erase(s32 index, NetIdTable *table) {
    IdEntry *entry = (IdEntry *)(index * 4 + table->tab);
    if (entry->a != 0xFFFF) {
        entry->b = 0;
        entry->a = 0xFFFF;
        if (--table->n == 0) {
            net_id_table_clear(table);
        }
    }
}
