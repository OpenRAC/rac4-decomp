/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } NetIdEntry;
typedef struct { s32 f0; u32 n; NetIdEntry *ids; } NetIdTable;
extern s32 net_id_table_create(void **arg0);
extern void net_id_table_erase(s32 idx, void *p);

/* For each bit set in the mask, starting at index base_index, erases the table entry if it holds id
   match_id and otherwise clears the bit. Returns 0, or 0xDAC2 for a missing mask, an empty table or
   a start past the end. */
s32 net_id_table_remove_from_mask(u8 *mask_bytes, u32 mask_size, u32 base_index, u32 match_id, NetIdTable *table) {
    u32 i;
    u32 bit;
    u32 index;
    u8 mask;
    u16 id;

    if (mask_bytes == NULL) {
        return 0xDAC2;
    }
    if (table == NULL) {
        net_id_table_create((void **)&table);
    }
    if (table->f0 == 0 || base_index >= table->n) {
        return 0xDAC2;
    }
    for (i = 0; i < mask_size; i++) {
        u8 *p;
        index = i * 8 + base_index;
        for (bit = 0, p = mask_bytes + i; bit < 8; bit++, index++) {
            mask = 1 << bit;
            if (*p & mask) {
                id = index;
                if (id <= table->n - 1) {
                    if (table->ids[id].id == match_id) {
                        net_id_table_erase(id, table);
                    } else {
                        *p &= ~mask;
                    }
                } else {
                    *p &= ~mask;
                }
            }
        }
    }
    return 0;
}
