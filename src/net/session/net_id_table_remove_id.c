/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } NetIdEntry;
typedef struct { s32 f0; u32 n; NetIdEntry *ids; } NetIdTable;
extern void net_id_table_create(NetIdTable **);
extern void net_id_table_erase(u32, NetIdTable *);
/* Erases every entry of table `table` that holds id. Does nothing for id 0xFFFF or an empty table; a
   NULL table is created first. */
void net_id_table_remove_id(u32 id, NetIdTable *table) {
    u32 i;
    if (table == 0) {
        net_id_table_create(&table);
    }
    if (id == 0xFFFF) {
        return;
    }
    if (table->f0 == 0) {
        return;
    }
    for (i = 0; i < table->n; i++) {
        if (table->ids[i].id == id) {
            net_id_table_erase(i, table);
        }
    }
}
