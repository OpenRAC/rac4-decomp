/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct UiTableColumn UiTableColumn;
struct UiTableColumn {
    s32 text;
    s32 href;
    s32 tooltip;
    s32 is_link;
    f32 width;
    s32 f14;
    s32 link_option;
    s32 align;
};

typedef struct UiTable UiTable;
struct UiTable {
    u8 padD0[0xD0];
    UiTableColumn *columns;
    u8 padD4[0x14];
    s32 selected_column;
};

extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_value(void *arg0);
extern s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
extern s32 ui_read_mode_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_enum_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern void html_decode_in_place(s8 *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 ui_table_parsed_column_count;
extern char str_grid_tag_cpp[];
extern u8 str_tool_tip_2[];
extern u8 str_col_width[];
extern u8 str_href_7[];
extern u8 str_link_option_4[];
extern u8 str_align_5[];

/* Reads one column's attributes from the element arg1 into the next entry of arg0's column table. */
s32 ui_table_parse_column(UiTable *arg0, void *arg1) {
    s32 link;

    if (arg1 == 0) {
        assert_fail(str_grid_tag_cpp, 0x503);
        return 0;
    }
    ui_read_float_attribute(arg1, str_col_width, &arg0->columns[ui_table_parsed_column_count].width);
    arg0->columns[ui_table_parsed_column_count].text = xml_node_value((void *)xml_node_first_child(arg1));
    arg0->columns[ui_table_parsed_column_count].href = 0;
    arg0->columns[ui_table_parsed_column_count].href = xml_node_attribute(arg1, str_href_7);
    ui_read_enum_attribute((s32)arg1, (s32)str_link_option_4, &link);
    arg0->columns[ui_table_parsed_column_count].link_option = link;
    arg0->columns[ui_table_parsed_column_count].is_link = arg0->columns[ui_table_parsed_column_count].href != 0;
    arg0->columns[ui_table_parsed_column_count].tooltip = xml_node_attribute(arg1, str_tool_tip_2);
    ui_read_mode_attribute((s32)arg1, (s32)str_align_5, &arg0->columns[ui_table_parsed_column_count].align);
    if (arg0->columns[ui_table_parsed_column_count].is_link != 0) {
        html_decode_in_place((s8 *)arg0->columns[ui_table_parsed_column_count].href);
        if (ui_table_parsed_column_count < arg0->selected_column) {
            arg0->selected_column = ui_table_parsed_column_count;
        }
    }
    ui_table_parsed_column_count++;
    return 1;
}
