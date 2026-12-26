/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
struct ListBox {
    char _p0[0xC4];
    s32 max_items;
    char _pC8[0x4];
    s32 item_count;
};

s32 assert_fail(void *, s32);
extern s32 ui_list_box_file_name[];

/* Returns the number of items in a list box. */
s32 ui_list_box_get_item_count(ListBox *list) {
    if (list->item_count > list->max_items) {
        assert_fail(ui_list_box_file_name, 0x113);
    }
    if (list->item_count < 0) {
        assert_fail(ui_list_box_file_name, 0x114);
    }
    return list->item_count;
}
