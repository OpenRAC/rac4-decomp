/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 net_field_cursor_next_id();

/* Returns the table entry of the next pending field, or 0. */
s32 *net_field_cursor_next_field(void *cursor) {
    s32 id;

    if (cursor == 0) {
        return 0;
    }
    id = net_field_cursor_next_id();
    if (id == 0xFFFF) {
        return 0;
    }
    return ((s32 **)(*(u32 *)((u8 *)*(void **)((u8 *)cursor + 4) + 8)))[id];
}
