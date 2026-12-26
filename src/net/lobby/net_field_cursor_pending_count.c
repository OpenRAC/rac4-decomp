/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct FieldCursor FieldCursor;
struct FieldCursor {
    char _p0[0xC];
    u32 pending_mask;
};

/* Returns the number of pending fields (bits set in the mask), or 0 for null. */
s32 net_field_cursor_pending_count(FieldCursor *cursor) {
    u32 v;
    u32 x;

    if (cursor == NULL) {
        return 0;
    }
    v = cursor->pending_mask;
    x = (v & 0x55555555) + ((v >> 1) & 0x55555555);
    x = (x & 0x33333333) + ((x >> 2) & 0x33333333);
    x = (x & 0x0F0F0F0F) + ((x >> 4) & 0x0F0F0F0F);
    x = (x & 0x00FF00FF) + ((x >> 8) & 0x00FF00FF);
    x = (x & 0xFFFF) + (x >> 16);
    return x & 0xFFFF;
}
