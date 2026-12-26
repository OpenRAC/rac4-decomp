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

extern s32 ui_list_box_file_name[];
extern void assert_fail(void *, s32);

/* Checks the index against the count and returns the table entry at that index. */
s32 ui_list_box_get_item(ListBox *arg0, s32 arg1) {
    if (arg0->item_count > arg0->max_items) {
        assert_fail(&ui_list_box_file_name, 0x219);
    }
    if (arg1 < 0 || arg1 >= arg0->item_count) {
        assert_fail(&ui_list_box_file_name, 0x21A);
    }
    if (arg0->items[arg1] == 0) {
        assert_fail(&ui_list_box_file_name, 0x21B);
    }
    return arg0->items[arg1];
}
