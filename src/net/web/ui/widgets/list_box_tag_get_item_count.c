/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0x250];
    s32 max_items;
    char _p254[0x4];
    s32 item_count;
};

void assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp;

/* Returns the number of items, after asserting the list's bounds. */
s32 list_box_tag_get_item_count(ListBoxTag *list) {
    if (list->max_items >= 0x65) {
        assert_fail(&str_list_box_tag_cpp, 0x163);
    }
    if (list->item_count > list->max_items) {
        assert_fail(&str_list_box_tag_cpp, 0x164);
    }
    if (list->item_count < 0) {
        assert_fail(&str_list_box_tag_cpp, 0x165);
    }
    return list->item_count;
}
