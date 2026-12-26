/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad00[0xC];
    u32 pending_mask;
    u16 next_id;
} FieldCursor;

/* Returns the index of the lowest pending field at or after the cursor position and moves the
   position there; 0xFFFF when none is left. */
u32 net_field_cursor_next_id(FieldCursor *cursor) {
    u16 bit;
    u32 mask;
    if (cursor == NULL) {
        return 0xFFFF;
    }
    bit = cursor->next_id;
    mask = cursor->pending_mask;
    while (bit < 0x20) {
        u32 v1 = mask >> bit;
        if (v1 & 1) {
            cursor->next_id = bit;
            return bit;
        }
        if (v1 == 0) {
            return 0xFFFF;
        }
        bit++;
    }
    cursor->next_id = -1;
    return 0xFFFF;
}
