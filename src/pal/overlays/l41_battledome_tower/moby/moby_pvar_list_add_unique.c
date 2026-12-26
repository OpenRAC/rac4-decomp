#include "common.h"
#include "names/pal/levels.h"

/* Adds an identifier to the moby's 16-entry list in its pvars unless it is already there.
   Returns 0 only when the list is full and lacks it. */
s32 moby_pvar_list_add_unique(void *moby, s32 id) {
    s32 *ids = *(s32 **)((u8 *)moby + 0xAC);
    s32 result = 0;
    s32 free_slot = -1;
    s32 index;

    for (index = 0; index < 16; ++index) {
        s32 value = ids[index];
        if (value == id) {
            return 1;
        }
        if (value == -1) {
            if (free_slot == -1) {
                free_slot = index;
            }
        }
    }
    if (free_slot != -1) {
        s32 *entry = ids + free_slot;
        result = 1;
        *entry = id;
    }
    return result;
}
