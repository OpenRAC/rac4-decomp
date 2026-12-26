/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0xC0];
    s32 items[1];
    char _pC4[0x18C];
    s32 max_items;
    s32 max_visible_items;
    s32 item_count;
    s32 selected_index;
    s32 first_visible;
};

extern void assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp[];

/* Logs each limit that the record at arg0 is past, then returns the entry at index f25C. */
s32 list_box_tag_get_selected_item(ListBoxTag *arg0) {
    if (arg0->item_count == 0) {
        return 0;
    }
    if (arg0->max_items >= 0x65) {
        assert_fail(str_list_box_tag_cpp, 0x190);
    }
    if (arg0->item_count > arg0->max_items) {
        assert_fail(str_list_box_tag_cpp, 0x191);
    }
    if (arg0->selected_index < arg0->first_visible) {
        assert_fail(str_list_box_tag_cpp, 0x192);
    }
    if (arg0->selected_index >= arg0->first_visible + arg0->max_visible_items) {
        assert_fail(str_list_box_tag_cpp, 0x193);
    }
    return arg0->items[arg0->selected_index];
}
