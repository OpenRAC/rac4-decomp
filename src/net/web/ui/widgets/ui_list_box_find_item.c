/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
struct ListBox {
    char _p0[0xC0];
    s32 *items;
    s32 max_items;
    s32 max_visible_rows;
    s32 item_count;
};

extern void assert_fail(char *arg0, s32 arg1);
extern s32 ui_list_box_file_name[];

/* Finds the index of a value in the array, or -1. */
s32 ui_list_box_find_item(ListBox *arg0, s32 arg1) {
    s32 i;

    if (arg0->item_count > arg0->max_items) {
        assert_fail((char *)ui_list_box_file_name, 0x180);
    }
    if (arg0->max_visible_rows > arg0->max_items) {
        assert_fail((char *)ui_list_box_file_name, 0x181);
    }
    for (i = 0; i < arg0->max_items; i++) {
        if (arg0->items[i] == arg1) {
            return i;
        }
    }
    return -1;
}
