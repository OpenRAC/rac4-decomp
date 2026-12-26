/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0x250];
    s32 max_items;
    s32 max_visible_items;
    s32 item_count;
    s32 selected_index;
    s32 first_visible;
};

s32 assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp[];

/* Adjusts the scroll position so that the selected item is visible; sets the selection to -1
   when there are none. */
void list_box_tag_scroll_to_selection(ListBoxTag *list) {
    if (list->max_items >= 0x65) {
        assert_fail(str_list_box_tag_cpp, 0x16D);
    }
    if (list->item_count > list->max_items) {
        assert_fail(str_list_box_tag_cpp, 0x16E);
    }
    if (list->selected_index < list->first_visible) {
        assert_fail(str_list_box_tag_cpp, 0x16F);
    }
    if (list->selected_index >= (list->first_visible + list->max_visible_items)) {
        assert_fail(str_list_box_tag_cpp, 0x170);
    }
    list->selected_index = -1;
}
