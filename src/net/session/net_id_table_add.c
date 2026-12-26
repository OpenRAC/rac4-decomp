/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u16 key;
    u16 pad;
    s32 event_handler;
    s32 receive_handler;
    s32 handler_context;
} Req;

typedef struct {
    s32 w0;
    Req slots[16];
    u32 count;
} Tbl;

extern Tbl net_id_table_short[];

/* Adds the request to the first free slot of the table unless its key is already there; returns 0, 2 or 0xD301. */
s32 net_id_table_add(Req *p, s32 *out) {
    s32 free;
    s32 i;
    u16 k;
    u32 n;
    Req *s;

    free = 16;
    if (p->event_handler == 0) {
        return 2;
    }
    if (p->receive_handler == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    if (p->key == 0) {
        return 2;
    }
    if (net_id_table_short[0].count >= 16) {
        return 0xD301;
    }
    for (i = 0; i < 16; i++) {
        k = net_id_table_short[0].slots[i].key;
        if (p->key == k) {
            return 0xD301;
        }
        if (k == 0) {
            if (free == 16) {
                free = i;
            }
        }
    }
    if (free != 16) {
        s = &net_id_table_short[0].slots[free];
        *s = *p;
        n = net_id_table_short[0].count;
        *out = net_id_table_short[0].w0;
        net_id_table_short[0].count = n + 1;
        return 0;
    }
    return 0xD301;
}
