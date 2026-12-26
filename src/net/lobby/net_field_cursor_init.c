#include "common.h"
#include "names/net.h"

/* Stores context, table and mask into the object at cursor when all three args are non-zero and returns 0, else -0x15. */
s32 net_field_cursor_init(void *cursor, s32 context, s32 table, s32 mask) {
    s32 ret;

    ret = -0x15;
    if (cursor != 0 && context != 0 && table != 0) {
        ret = 0;
        *(s32 *)((u8 *)cursor + 0x0) = context;
        *(s32 *)((u8 *)cursor + 0x4) = table;
        *(s32 *)((u8 *)cursor + 0xC) = mask;
        *(s32 *)((u8 *)cursor + 0x8) = mask;
        *(s16 *)((u8 *)cursor + 0x10) = 0;
    }
    return ret;
}
