#include "common.h"
#include "names/levels.h"

/* Returns the address of the 0x100-byte entry at the index, or 0 when past the count. */
s32 mp_list_box_get_entry(void *list, s32 index) {
    if (index < *(s32 *)((u8 *)list + 0x85C)) {
        return (s32)((u8 *)list + ((index << 8) + 0x860));
    }
    return 0;
}
