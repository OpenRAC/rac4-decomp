#include "common.h"

extern s32 D_00314294[];
/* Returns whether the word pointed to by the chosen list entry is nonzero. A negative index
   selects the entry at +0x54 of the list at D_00314294. */
s32 func_L00_00651088(s32 index) {
    u8 *list;
    s32 entry_index;
    u8 *entry;

    list = (u8 *)D_00314294;
    entry_index = index;
    if (entry_index < 0) {
        entry_index = *(s32 *)(list + 0x54);
        entry = NULL;
        if (entry_index < 0) {
            goto done;
        }
    }
    entry = *(u8 **)(list + 0x34) + entry_index * 0x18;
done:
    return **(s32 **)(entry + 8) != 0;
}
