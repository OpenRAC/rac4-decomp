/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } NetIdEntry;
typedef struct { s32 f0; u32 n; NetIdEntry *ids; } NetIdTable;
extern s32 net_id_table_create(void **arg0);
extern void net_id_table_erase(s32 idx, void *p);

/* Erases the entry at index arg0 when it holds id `id`. Returns 0, or 0xDAC2 when it does not. */
s32 net_id_table_remove_pair(u32 index, u32 id, NetIdTable *table) {
    if (table == 0) {
        net_id_table_create((void **)&table);
    }
    if (id == 0xFFFF) {
        return 0xDAC2;
    }
    if (table->f0 == 0 || index >= table->n) {
        return 0xDAC2;
    }
    if (table->ids[index].id != id) {
        return 0xDAC2;
    }
    net_id_table_erase(index, table);
    return 0;
}
