/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_field_cursor_next_id();

/* Null-checked wrapper of `net_field_cursor_next_id`: returns the next pending field index, or 0xFFFF. */
s32 net_field_cursor_peek_id(s32 cursor) {
    s32 var_v0;

    var_v0 = 0xFFFF;
    if (cursor != 0) {
        var_v0 = net_field_cursor_next_id();
    }
    return var_v0;
}
