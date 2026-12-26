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
};

s32 assert_fail(void *, s32);
extern s32 ui_list_box_file_name[];

/* Returns the number of rows a list box shows. */
s32 ui_list_box_get_visible_rows(ListBox *list) {
    if (list->item_count > list->max_items) {
        assert_fail(ui_list_box_file_name, 0x211);
    }
    if (list->max_visible_rows > list->max_items) {
        assert_fail(ui_list_box_file_name, 0x212);
    }
    return list->max_visible_rows;
}
