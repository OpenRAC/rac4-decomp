/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0x250];
    s32 max_items;
    char _p254[0x4];
    s32 item_count;
    s32 selected_index;
};

void assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp;

/* Returns the selected item index, after asserting the list's bounds. */
s32 list_box_tag_get_selection(ListBoxTag *list) {
    s32 temp_v1;

    if (list->max_items >= 0x65) {
        assert_fail(&str_list_box_tag_cpp, 0x287);
    }
    if (list->item_count > list->max_items) {
        assert_fail(&str_list_box_tag_cpp, 0x288);
    }
    temp_v1 = list->item_count;
    if ((list->selected_index >= temp_v1) && (temp_v1 != 0)) {
        assert_fail(&str_list_box_tag_cpp, 0x289);
    }
    return list->selected_index;
}
