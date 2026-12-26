/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } NetIdEntry;
typedef struct { s32 f0; u32 n; NetIdEntry *ids; } NetIdTable;
extern s32 net_id_table_create(void **arg0);

/* Translates a bit mask of indices, starting at index base_index, into a list of ids in out_ids with the
   count in *out_count. An index past the end gives 0xFFFF; an empty table or a start past the end
   gives a single 0xFFFF. */
void net_id_table_mask_to_ids(u8 *mask_bytes, u32 mask_size, u32 base_index, u16 *out_ids, u32 *out_count, NetIdTable *table) {
    u16 count;
    u32 i;
    u32 bit;
    u16 id;
    u32 index;
    u8 mask;

    if (mask_bytes == NULL) {
        return;
    }
    if (table == NULL) {
        net_id_table_create((void **)&table);
    }
    if (table->f0 == 0 || base_index >= table->n) {
        *out_ids = 0xFFFF;
        *out_count = 1;
        return;
    }
    count = 0;
    for (i = 0; i < mask_size; i++) {
        index = i * 8 + base_index;
        for (bit = 0; bit < 8; bit++, index++) {
            mask = 1 << bit;
            if (mask_bytes[i] & mask) {
                id = index;
                if (id >= table->n) {
                    out_ids[count] = 0xFFFF;
                } else {
                    out_ids[count] = table->ids[id].id;
                }
                count++;
            }
        }
    }
    *out_count = count;
}
