/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 lo;
    u32 hi;
} Pair;

extern s32 net_record_ops[];
extern s32 net_field_cursor_write(void *, Pair *);

/* For each of the schema entries whose bit is set in mask, fetches its pair through the handler table and adds it with `net_field_cursor_write`; -0x15 on bad arguments. */
s32 net_field_cursor_write_record(s32 *cursor, s32 schema, u32 mask, s32 data) {
    s32 *tbl;
    u32 n;
    u16 i;
    s32 (*bitOf)(s32, s32);
    Pair p;

    tbl = net_record_ops;
    n = ((u32 (*)(s32))tbl[7])(schema);
    if (cursor == NULL) {
        return -0x15;
    }
    if (schema == 0) {
        return -0x15;
    }
    if (data == 0) {
        return -0x15;
    }
    if (cursor[1] != ((s32 (*)(s32))tbl[13])(schema)) {
        return -0x15;
    }
    i = 0;
    if (n != 0) {
        bitOf = (s32 (*)(s32, s32))tbl[5];
        do {
            if (mask & (1 << bitOf(schema, i))) {
                p = ((Pair (*)(s32, s32, s32))tbl[2])(schema, i, data);
                net_field_cursor_write(cursor, &p);
            }
            i++;
        } while (i < n);
    }
    return 0;
}
