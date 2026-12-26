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
    char _p25C[0x4];
    s32 first_visible;
};

void assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp[];

/* Returns the index of the first visible item, after asserting that it is in range. */
s32 list_box_tag_get_scroll(ListBoxTag *list) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;

    if (list->max_items >= 0x65) {
        assert_fail(str_list_box_tag_cpp, 0x29A);
    }
    if (list->item_count > list->max_items) {
        assert_fail(str_list_box_tag_cpp, 0x29B);
    }
    temp_v1 = list->item_count;
    temp_v0 = list->max_visible_items;
    temp_a1 = list->first_visible;
    if (temp_v0 < temp_v1) {
        if ((temp_v1 - temp_v0) < temp_a1) {
            assert_fail(str_list_box_tag_cpp, 0x29E);
        }
    } else if (temp_a1 >= temp_v1) {
        assert_fail(str_list_box_tag_cpp, 0x2A2);
    }
    return list->first_visible;
}
