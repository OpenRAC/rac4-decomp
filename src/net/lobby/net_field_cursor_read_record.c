/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_field_cursor_peek_id(s32 arg0);
extern void net_field_cursor_read_into_field(void *, void *, s32);
extern s32 net_schema_ops[];
extern s32 net_record_ops[];

typedef struct { u32 lo; u32 hi; } Pair;
extern s32 net_field_cursor_skip_value(void *, Pair);

/* Walks the slot bits of cursor through the handler tables until the 0xFFFF end marker; returns -0x15 on a bad step. */
s32 net_field_cursor_read_record(void *cursor, s32 schema, s32 data) {
    s32 *s1;
    s32 id;
    Pair sp;

    if (cursor == NULL) {
        return -0x15;
    }
    if (schema == 0) {
        return -0x15;
    }
    if (data == 0) {
        return -0x15;
    }
    s1 = (s32 *)cursor;
    if (s1[1] != ((s32 (*)(s32))net_record_ops[13])(schema)) {
        return -0x15;
    }
    while ((id = net_field_cursor_peek_id((s32)cursor)) != 0xFFFF) {
        sp = ((Pair (*)(s32, s32, s32))net_record_ops[3])(schema, id, data);
        if (sp.lo != 0) {
            net_field_cursor_read_into_field(cursor, &sp, 0);
            continue;
        }
        sp = ((Pair (*)(s32, s32, s32))net_schema_ops[2])(s1[1], id, 0);
        if (net_field_cursor_skip_value(cursor, sp) == 0) {
            return -0x15;
        }
        s1[3] = s1[3] & ~(1 << id);
    }
    return 0;
}
