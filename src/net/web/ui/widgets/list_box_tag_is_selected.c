/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0xC0];
    s32 items[0x39];
    char _p1A4[0xAC];
    s32 max_items;
    char _p254[0x4];
    s32 item_count;
    s32 selected_index;
};

extern void assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp;

/* Checks the list state for index arg1, reporting each broken invariant, and returns whether arg1 is the field at +0x25C. */
s32 list_box_tag_is_selected(ListBoxTag *arg0, s32 arg1) {
    if (arg0->max_items >= 0x65) {
        assert_fail(&str_list_box_tag_cpp, 0x290);
    }
    if (arg0->item_count > arg0->max_items) {
        assert_fail(&str_list_box_tag_cpp, 0x291);
    }
    if (arg1 >= arg0->item_count) {
        assert_fail(&str_list_box_tag_cpp, 0x292);
    }
    if (arg0->items[arg1] == 0) {
        assert_fail(&str_list_box_tag_cpp, 0x293);
    }
    return arg1 == arg0->selected_index;
}
