#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 vendor_menu_list_short[];
/* Returns whether the first word of the data of list row index (the selected row when negative)
   is nonzero, which rules out headings. */
s32 vendor_menu_row_selectable(s32 index) {
    u8 *list;
    s32 row;
    u8 *item;

    list = (u8 *)vendor_menu_list_short;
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
