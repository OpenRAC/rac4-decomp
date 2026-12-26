#include "common.h"
#include "names/net.h"
/* Returns the element of the table at +0xD0 indexed by the value at +0xC8. */
s32 select_tag_get_current_value(void *arg0) {
    s32 idx = *(s32 *)((u8 *)arg0 + 0xC8);
    s32 *base = *(s32 **)((u8 *)arg0 + 0xD0);
    idx = (idx << 2) + (u32)base;
    return *(s32 *)idx;
}
