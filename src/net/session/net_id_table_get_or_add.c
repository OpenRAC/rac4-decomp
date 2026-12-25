/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } IdEntry;
typedef struct { s32 f0; u32 n; IdEntry *ids; } IdTable;
extern void net_id_table_create(IdTable **arg0);
extern s32 func_01EAC9A8(u32 arg0, IdTable *arg1);
extern s32 func_01EACA50(u32 arg0, IdTable *arg1);
extern void net_id_table_store(s32 arg0, s32 arg1, IdTable *arg2);

/* Stores *arg1 at index arg0 if that entry is empty, growing the table as needed, and returns 0.
   If the entry is taken, returns its id in *arg1 with 0xDAC2; also 0xDAC2 for id 0xFFFF and
   0xDAC4 on allocation failure. */
s32 net_id_table_get_or_add(u32 index, u32 *id, IdTable *table) {
    if (table == 0) {
        net_id_table_create(&table);
    }
    if (*id == 0xFFFF) {
        return 0xDAC2;
    }
    if (table->n == 0) {
        if (func_01EAC9A8(index, table) != 0) {
            return 0xDAC4;
        }
        net_id_table_store(index, *id, table);
        return 0;
    }
    if (index >= table->n) {
        if (func_01EACA50(index, table) != 0) {
            return 0xDAC4;
        }
        net_id_table_store(index, *id, table);
        return 0;
    }
    if (table->ids[index].id == 0xFFFF) {
        net_id_table_store(index, *id, table);
        return 0;
    }
    *id = table->ids[index].id;
    return 0xDAC2;
}
