/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u16 id; u16 f2; } Id_4;
typedef struct { s32 f0; u32 n; Id_4 *ids; } Tbl_c;
extern s32 net_id_table_create(void **arg0);
extern s32 func_01EAC9A8(u32 arg0, Tbl_c *arg1);
extern s32 func_01EACA50(s32 arg0, s32 *arg1);
extern void net_id_table_store(s32 arg0, s32 arg1, s32 *arg2);
extern void net_id_table_erase(s32 idx, void *p);

/* Gives every entry whose bit is set in the mask its value (one value, or one each), growing the table first. */
s32 func_01EAC7D0(u8 *mask, u32 count, s32 base, u16 *values, u32 mode, Tbl_c *table)
{
    u16 value = 0;
    u16 next;
    u16 last;
    u16 id;
    u32 i;
    u32 j;
    s32 at;

    if (table == 0) {
        net_id_table_create((void **)&table);
    }
    last = count * 8 + base - 1;
    if (table->n == 0) {
        if (func_01EAC9A8(last, table) != 0) {
            return 0xDAC4;
        }
    }
    if (last >= table->n) {
        if (func_01EACA50(last, (s32 *)table) != 0) {
            return 0xDAC4;
        }
    }
    if (mode == 1) {
        value = values[0];
    }
    next = 0;
    for (i = 0; i < count; i++) {
        at = i * 8 + base;
        for (j = 0; j < 8; j++, at++) {
            u8 bit = 1 << j;

            if (mask[i] & bit) {
                id = at;
                if (mode >= 2) {
                    value = values[next];
                }
                if (table->ids[id].id == 0xFFFF) {
                    if (value != 0xFFFF) {
                        net_id_table_store(id, value, (s32 *)table);
                    }
                } else if (value == 0xFFFF) {
                    net_id_table_erase(id, table);
                } else {
                    table->ids[id].id = value;
                }
                next++;
            }
        }
    }
    return 0;
}
