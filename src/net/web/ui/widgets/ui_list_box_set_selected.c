/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
struct ListBox {
    char _p0[0xC4];
    s32 max_items;
    char _pC8[0x4];
    s32 item_count;
    s32 selected_index;
};

s32 assert_fail(void *, s32);
extern s32 ui_list_box_file_name;

/* Selects item `index` of a list box. Returns 1. */
s32 ui_list_box_set_selected(ListBox *list, s32 index) {
    if (list->item_count > list->max_items) {
        assert_fail(&ui_list_box_file_name, 0x137);
    }
    if ((index < 0) || (index >= list->item_count)) {
        assert_fail(&ui_list_box_file_name, 0x138);
    }
    list->selected_index = index;
    return 1;
}
