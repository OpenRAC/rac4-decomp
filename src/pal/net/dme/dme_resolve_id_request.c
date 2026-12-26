/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct { u16 id; u16 f2; } Id_4;
typedef struct { s32 f0; u32 n; Id_4 *ids; } Tbl_c;
typedef struct {
    u8 pad0[0x40C];
    Tbl_c *id_table;
} Connection;

extern void net_id_table_get(u32 idx, u32 *out, Tbl_c *t);
extern s32 net_id_table_get_or_add(u32 arg0, u32 *arg1, Tbl_c *arg2);
extern s32 net_id_table_remove_pair(u32 arg0, u32 arg1, Tbl_c *arg2);
extern void net_id_table_mask_to_ids(u8 *arg0, u32 arg1, u32 arg2, u16 *arg3, u32 *arg4, Tbl_c *arg5);
extern s32 net_id_table_claim_masked(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, Tbl_c *arg4);
extern s32 net_id_table_remove_from_mask(u8 *arg0, u32 arg1, u32 arg2, u32 arg3, Tbl_c *arg4);

/* Runs one step of the table request in *state on index or the mask `mask`, advancing *state; 0x31 on a failed call. */
s32 dme_resolve_id_request(Connection *connection, u32 index, u16 *key, u8 *mask, u32 length, u32 base, u16 *keys, u32 *key_count, s32 *state, u32 requested_key) {
    s32 error = 0;
    u32 id = 0;

    switch (*state) {
    case 1:
        net_id_table_get(index, &id, connection->id_table);
        *state = 7;
        *key = id;
        break;
    case 2:
        id = requested_key;
        if (net_id_table_get_or_add(index, &id, connection->id_table) == 0) {
            *state = 8;
            *key = id;
        } else {
            error = 0xDAC7;
        }
        break;
    case 3:
        id = requested_key;
        if (net_id_table_remove_pair(index, id, connection->id_table) == 0) {
            *state = 10;
            *key = 0xFFFF;
        } else {
            error = 0xDAC7;
        }
        break;
    case 4:
        net_id_table_mask_to_ids(mask, length, base, keys, key_count, connection->id_table);
        *state = 11;
        break;
    case 5:
        id = requested_key;
        if (net_id_table_claim_masked(mask, length, base, id, connection->id_table) == 0) {
            *state = 12;
            *key = id;
            *key_count = 1;
            *keys = id;
        } else {
            error = 0xDAC7;
        }
        break;
    case 6:
        id = requested_key;
        if (net_id_table_remove_from_mask(mask, length, base, id, connection->id_table) == 0) {
            *state = 14;
            *key_count = 1;
            *keys = 0xFFFF;
        } else {
            error = 0xDAC7;
        }
        break;
    }
    if (error != 0) {
        return 0x31;
    }
    return 0;
}
