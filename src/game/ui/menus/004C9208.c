#include "common.h"

extern s32 D_30E494[];
/* Returns whether the first word of the data of list row index (the selected row when negative)
   is nonzero, which rules out headings. */
s32 func_004C9208(s32 index) {
    u8 *list;
    s32 row;
    u8 *item;

    list = (u8 *)D_30E494;
    row = index;
    if (row < 0) {
        row = *(s32 *)(list + 0x54);
        item = NULL;
        if (row < 0) {
            goto done;
        }
    }
    item = *(u8 **)(list + 0x34) + row * 0x18;
done:
    return **(s32 **)(item + 8) != 0;
}
