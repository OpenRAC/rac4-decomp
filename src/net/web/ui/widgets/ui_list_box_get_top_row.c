/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
struct ListBox {
    char _p0[0xC4];
    s32 max_items;
    s32 max_visible_rows;
    s32 item_count;
    char _pD0[0x4];
    s32 top_row;
};

void assert_fail(void *, s32);
extern s32 ui_list_box_file_name;

/* Returns the first visible row of a list box. */
s32 ui_list_box_get_top_row(ListBox *list) {
    s32 temp_a1;
    s32 temp_v0;

    if (list->item_count > list->max_items) {
        assert_fail(&ui_list_box_file_name, 0x202);
    }
    temp_v0 = list->max_visible_rows;
    temp_a1 = list->top_row;
    if (temp_v0 < list->item_count) {
        if ((list->item_count - temp_v0) < temp_a1) {
            assert_fail(&ui_list_box_file_name, 0x205);
        }
    } else if (temp_a1 >= list->item_count) {
        assert_fail(&ui_list_box_file_name, 0x209);
    }
    return list->top_row;
}
