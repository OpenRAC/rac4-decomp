/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(const char *, s32);
extern s32 ui_list_box_file_name[];

/* Removes an item from a list box, moving the later items, the selection and the scroll
   position. Returns 0 when the item is not found. */
s32 ui_list_box_remove_item(u8 *list_box) {
    s32 (*fn)(u8 *);
    s32 item_count;
    s32 top_row;
    s32 count;
    s32 index;
    s32 i;
    s32 *items;

    fn = *(s32 (**)(u8 *))(*(u8 **)(list_box + 0xB0) + 0x80);
    index = fn(list_box);
    if (index == -1) {
        return 0;
    }
    item_count = *(s32 *)(list_box + 0xCC);
    if (index >= item_count) {
        assert_fail((const char *)ui_list_box_file_name, 0x1D6);
        return 0;
    }
    i = index;
    while (i < *(s32 *)(list_box + 0xCC) - 1) {
        items = *(s32 **)(list_box + 0xC0);
        items[i] = items[i + 1];
        if (*(s32 *)(list_box + 0xD0) == i + 1) {
            *(s32 *)(list_box + 0xD0) = i;
        }
        i++;
    }
    top_row = *(s32 *)(list_box + 0xD4);
    if (index < top_row + *(s32 *)(list_box + 0xC8)) {
        if (top_row > 0) {
            *(s32 *)(list_box + 0xD4) = top_row - 1;
        }
    }
    count = *(s32 *)(list_box + 0xCC) - 1;
    *(s32 *)(list_box + 0xCC) = count;
    (*(s32 **)(list_box + 0xC0))[count] = 0;
    return 1;
}
