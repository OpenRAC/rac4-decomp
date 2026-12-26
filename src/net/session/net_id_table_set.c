/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } NetIdEntry;
typedef struct { s32 f0; u32 n; NetIdEntry *ids; } NetIdTable;
extern s32 net_id_table_create(void **arg0);
extern s32 net_id_table_allocate(u32 arg0, NetIdTable *arg1);
extern s32 net_id_table_grow(s32 arg0, s32 *arg1);
extern void net_id_table_store(s32 arg0, s32 arg1, s32 *arg2);
extern void net_id_table_erase(s32 idx, void *p);

/* Sets the entry at index arg0 to id arg1, growing the table as needed; id 0xFFFF erases the
   entry. Returns 0 or 0xDAC4. */
s32 net_id_table_set(u32 index, u32 id, NetIdTable *table) {
    if (table == 0) {
        net_id_table_create((void **)&table);
    }
    if (table->n == 0) {
        if (id != 0xFFFF) {
            if (net_id_table_allocate(index, table) != 0) {
                return 0xDAC4;
            }
            net_id_table_store(index, id, (s32 *)table);
            return 0;
        }
        return 0;
    }
    if (index >= table->n) {
        if (id != 0xFFFF) {
            if (net_id_table_grow(index, (s32 *)table) != 0) {
                return 0xDAC4;
            }
            net_id_table_store(index, id, (s32 *)table);
            return 0;
        }
        return 0;
    }
    if (table->ids[index].id == 0xFFFF) {
        if (id != 0xFFFF) {
            net_id_table_store(index, id, (s32 *)table);
            return 0;
        }
        return 0;
    }
    if (id == 0xFFFF) {
        net_id_table_erase(index, table);
        return 0;
    }
    table->ids[index].id = id;
    return 0;
}
