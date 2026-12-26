/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct UiTableOwnRow UiTableOwnRow;
struct UiTableOwnRow {
    f32 height;
    s32 f4;
    s32 f8;
    s32 fC;
    UiTableOwnRow *cells;
    s32 text_color;
};

typedef struct UiTableRowSlot UiTableRowSlot;
struct UiTableRowSlot {
    f32 height;
    f32 f4;
    s32 class_name;
    u32 fC;
};

typedef struct UiTable UiTable;
struct UiTable {
    u8 pad0[0xB8];
    s32 column_count;
    u8 padBC[0x8];
    s32 row_count;
    u8 padC8[0x4];
    UiTableOwnRow **cell_rows;
    u8 padD0[0x4];
    UiTableRowSlot *row_slots;
    UiTableOwnRow *own_row;
    u8 padDC[0x84];
    f32 own_row_spacing;
};

extern s32 ui_table_parsed_row_count;
extern char str_grid_tag_cpp[];
extern u8 str_class_11[];
extern u8 str_row_height[];
extern u8 str_text_color_9[];
extern u8 str_space_below_bottom_row[];
extern u8 str_cell[];

extern s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
extern s32 ui_read_color_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_next(s32 *arg0);
extern s32 libc_strcmp(void *arg0, const u8 *arg1);
extern s32 ui_table_parse_cell(UiTable *arg0, s32 arg1, UiTableOwnRow *arg2);
extern void assert_fail(char *arg0, s32 arg1);

/* Reads one row element: its score and name, then each of its column children into the row's cells. */
s32 ui_table_parse_row(UiTable *arg0, s32 node, s32 mine) {
    UiTableRowSlot *row;
    s32 i;
    s32 child;
    s32 name;
    s32 in_range;
    UiTableOwnRow *cell;

    if (arg0->row_count <= 0) {
        return 1;
    }
    if (mine == 0) {
        row = &arg0->row_slots[ui_table_parsed_row_count];
    } else {
        row = (UiTableRowSlot *)arg0->own_row;
        ui_read_float_attribute((void *)node, str_space_below_bottom_row, &arg0->own_row_spacing);
        ui_read_color_attribute(node, (s32)str_text_color_9, &arg0->own_row->text_color);
    }
    if (node == 0) {
        assert_fail(str_grid_tag_cpp, 0x48A);
        return 0;
    }
    i = 0;
    ui_read_float_attribute((void *)node, str_row_height, &row->height);
    row->class_name = xml_node_attribute((void *)node, str_class_11);
    for (child = xml_node_first_child((void *)node); child != 0; child = xml_node_next((s32 *)child)) {
        name = xml_node_name((void *)child);
        if (name != 0 && libc_strcmp((void *)name, str_cell) == 0) {
            in_range = mine != 0 || ui_table_parsed_row_count < arg0->row_count;
            if (in_range) {
                if (i < arg0->column_count) {
                    if (mine == 0) {
                        cell = &arg0->cell_rows[ui_table_parsed_row_count][i];
                    } else {
                        cell = &arg0->own_row->cells[i];
                    }
                    i++;
                    ui_table_parse_cell(arg0, child, cell);
                } else {
                    assert_fail(str_grid_tag_cpp, 0x4B4);
                }
            } else if (mine == 0) {
                assert_fail(str_grid_tag_cpp, 0x4BA);
            }
        }
    }
    if (mine == 0) {
        ui_table_parsed_row_count++;
    }
    return 1;
}
