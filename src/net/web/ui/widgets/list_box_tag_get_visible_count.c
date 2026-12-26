/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0x250];
    s32 max_items;
    s32 max_visible_items;
    s32 item_count;
};

s32 assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp[];

/* Returns the number of visible rows, after asserting the list's bounds. */
s32 list_box_tag_get_visible_count(ListBoxTag *list) {
    if (list->max_items >= 0x65) {
        assert_fail(str_list_box_tag_cpp, 0x2AA);
    }
    if (list->item_count > list->max_items) {
        assert_fail(str_list_box_tag_cpp, 0x2AB);
    }
    if (list->max_visible_items > list->max_items) {
        assert_fail(str_list_box_tag_cpp, 0x2AC);
    }
    return list->max_visible_items;
}
