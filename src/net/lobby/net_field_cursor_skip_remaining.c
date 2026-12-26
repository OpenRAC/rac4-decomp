/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u32 a; u32 b; } Pair;
s32 net_field_cursor_next_id(void *);
s32 net_field_cursor_skip_value(void *, Pair);
extern s32 net_schema_definition_getter[];

// Walks the set bits in cursor's mask at +0xC, calling the `net_schema_definition_getter` handler for each index and clearing its bit after `net_field_cursor_skip_value` accepts the result; returns 0 on success, -0x15 on a null cursor or a rejected result.
s32 net_field_cursor_skip_remaining(s32 *cursor)
{
    Pair r;
    s32 id;
    Pair (*fn)(s32, s32, s32);

    if (cursor == NULL) {
fail:
        return -0x15;
    }
    id = net_field_cursor_next_id(cursor);
    if (id != 0xFFFF) {
        if (cursor[3] != 0) {
            fn = (Pair (*)(s32, s32, s32))net_schema_definition_getter[0];
            do {
                r = fn(cursor[1], id, 0);
                if (net_field_cursor_skip_value(cursor, r) == 0) {
                    goto fail;
                }
                cursor[3] = (s32)(cursor[3] & ~(1 << id));
                id = net_field_cursor_next_id(cursor);
                if (id == 0xFFFF) {
                    return 0;
                }
            } while (cursor[3] != 0);
        }
    }
    return 0;
}
