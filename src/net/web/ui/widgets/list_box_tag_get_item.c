/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_list_box_tag_cpp[];

typedef struct ListBoxTag { char _p0[0xC0]; s32 items[1]; char _pC4[0x18C]; s32 max_items; s32 max_visible_items; s32 item_count; } ListBoxTag;

/* Bounds-checks the index and returns the table entry at 0xC0 + idx * 4. */
s32 list_box_tag_get_item(ListBoxTag *arg0, s32 arg1) {
    if (arg0->item_count == 0) {
        return 0;
    }
    if (arg0->max_items >= 0x65) {
        assert_fail((char *)str_list_box_tag_cpp, 0x180);
    }
    if (arg0->item_count > arg0->max_items) {
        assert_fail((char *)str_list_box_tag_cpp, 0x181);
    }
    if (arg1 < 0 || arg1 >= arg0->item_count) {
        assert_fail((char *)str_list_box_tag_cpp, 0x182);
    }
    if (arg0->items[arg1] == 0) {
        assert_fail((char *)str_list_box_tag_cpp, 0x183);
    }
    return arg0->items[arg1];
}
