/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } NetIdEntry;
typedef struct { s32 f0; u32 n; NetIdEntry *ids; } NetIdTable;
extern void net_id_table_create(NetIdTable **);
/* Stores in *out_id the id at index `index` of table `table`, or 0xFFFF when there is none. */
void net_id_table_get(u32 index, u32 *out_id, NetIdTable *table) {
    u32 v;
    if (table == 0) {
        net_id_table_create(&table);
    }
    if (table->f0 != 0 && index < table->n) {
        if (table->ids[index].id != 0xFFFF) {
            *out_id = table->ids[index].id;
            return;
        }
    }
    *out_id = 0xFFFF;
}
