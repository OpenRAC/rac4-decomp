/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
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

void assert_fail(void *, s32);
extern s32 ui_list_box_file_name;

/* Returns the selected item index of a list box. */
s32 ui_list_box_get_selected(ListBox *list) {
    if (list->item_count > list->max_items) {
        assert_fail(&ui_list_box_file_name, 0x190);
    }
    if ((list->selected_index >= list->item_count) && (list->item_count != 0)) {
        assert_fail(&ui_list_box_file_name, 0x191);
    }
    return list->selected_index;
}
