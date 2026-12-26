/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xB4];
    s32 visible_column_count;
    s32 column_count;
    u8 padBC[0xE8 - 0xBC];
    s32 selected_column;
    s32 fixed_column_count;
    s32 *column_order;
} UiTable;

extern void assert_fail(void *, s32);
extern void ui_table_scroll_columns(UiTable *, s32);
extern void ui_table_layout_columns(UiTable *);
extern char str_grid_tag_cpp[];

/* Sets the list's selected index and, when it lies outside the shown range, scrolls the list and
   redraws it. */
void ui_table_set_selected_column(UiTable *obj, s32 index) {
    s32 count;
    s32 first;
    s32 top;

    if (index < 0 || index >= obj->column_count) {
        assert_fail(str_grid_tag_cpp, 0x689);
    }
    count = obj->fixed_column_count;
    obj->selected_column = index;
    if (count <= 0) {
        first = obj->column_order[0];
        if (index < first) {
            ui_table_scroll_columns(obj, index);
            ui_table_layout_columns(obj);
        } else if (index >= first + obj->visible_column_count) {
            ui_table_scroll_columns(obj, index - obj->visible_column_count + 1);
            ui_table_layout_columns(obj);
        }
    } else {
        top = count;
        if (index < top) {
            if (index < 0) {
                assert_fail(str_grid_tag_cpp, 0x6AA);
            }
            ui_table_scroll_columns(obj, top);
            ui_table_layout_columns(obj);
        } else if (index < obj->column_order[top]) {
            ui_table_scroll_columns(obj, index);
            ui_table_layout_columns(obj);
        } else if (obj->column_order[obj->visible_column_count - 1] < index) {
            top = index + (count - obj->visible_column_count) + 1;
            ui_table_scroll_columns(obj, top);
            ui_table_layout_columns(obj);
        }
    }
}
