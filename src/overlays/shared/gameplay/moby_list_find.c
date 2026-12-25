#include "common.h"
#include "names/levels.h"

/* Returns 1 when the item is in the list, storing its index if a pointer is given. */
s32 moby_list_find(const u8 *list, const void *item, s32 *out_index)
{
    s32 i;
    s32 count;
    if (item == NULL) {
        return 0;
    }
    count = *(const s32 *)(list + 0x40);
    for (i = 0; i < count; i++) {
        if (*(const void *const *)((u32)list + (u32)i * 4u) == item) {
            if (out_index != NULL) {
                *out_index = i;
            }
            return 1;
        }
    }
    return 0;
}
