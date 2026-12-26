/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Window {
    s32 node;
    u8 pad4[0xC];
    s32 is_selectable;
    u8 pad14[0x64];
    s32 tool_tip;
    s32 tool_tip_tag_name;
    u8 pad80[0x20];
    u8 style_class[0x10];
    void *methods;
    s32 visible_column_count;
    s32 column_count;
    s32 visible_row_count;
    s32 max_visible_rows;
    s32 row_count;
    u8 padC8[0x14];
    f32 column_width;
    f32 row_height;
    u8 padE4[4];
    s32 fE8;
    s32 locked_column_count;
    void *fF0;
    u8 padF4[0x10];
    s32 f104;
    u8 pad108[0x18];
    s32 cell_font_size;
    s32 cell_alignment;
    s32 text_color;
    s32 line_color;
    s32 fill_color;
    s32 highlight_text_color;
    s32 highlight_line_color;
    s32 highlight_fill_color;
    s32 border_width;
    s32 border_height;
    s32 border_line_color;
    s32 border_fill_color;
    s32 border_class;
    u8 pad154[4];
    s32 border_highlight_line_color;
    s32 border_highlight_fill_color;
    u8 pad160[4];
    f32 vertical_scrollbar_width;
    f32 horizontal_scrollbar_height;
    s32 f16C;
    s32 side_wrap_enabled;
    s32 vertical_wrap_enabled;
    s32 f178;
    s32 is_navigating_cells;
} Window;

extern s32 libc_strcmp(const char *, const char *) __attribute__((pure));
extern s32 xml_node_attribute(s32, void *);
extern s32 ui_read_int_attribute(s32, void *, s32 *);
extern s32 ui_read_bool_attribute(s32, void *, s32 *);
extern s32 ui_read_float_attribute(s32, void *, f32 *);
extern s32 ui_read_mode_attribute(s32, void *, s32 *);
extern s32 ui_read_color_attribute(s32, void *, s32 *);
extern s32 ui_read_string_attribute(s32, void *, void *);
extern void ui_widget_init(void *);
extern void ui_table_set_defaults(Window *);
extern s32 ui_table_alloc_cells(Window *);
extern void ui_table_select_first_cell(Window *);
extern void ui_table_parse_elements(Window *);
extern void ui_table_alloc_column_order(Window *);
extern void assert_fail(const char *, s32);
extern s32 web_ui_next_element_id;
extern u8 ui_table_vtable[];
extern char str_selectable_7[], str_false_6[], str_num_cols[], str_num_total_cols[], str_grid_tag_cpp[], str_num_vis_cols[], str_num_locked_cols[];
extern char str_num_vis_rows[], str_num_total_rows[], str_vertical_wrap_enabled[], str_side_wrap_enabled[], str_class_11[], str_tool_tip_tag_name_2[], str_tool_tip_2[];
extern char str_col_width[], str_row_height[], str_cell_font_size[], str_cell_align[], str_text_color_9[], str_line_color_8[], str_fill_color_7[];
extern char str_highlight_text_color_6[], str_highlight_line_color_6[], str_highlight_fill_color_6[], str_border_width[], str_border_height[], str_border_line_color[], str_border_fill_color[];
extern char str_border_highlight_line_color[], str_border_highlight_fill_color[], str_border_class[], str_vertical_scrollbar_width[], str_horizontal_scrollbar_height[], str_scrollbar_class[], str_grid_is_modal[];

/* Sets a table window up: defaults first, then sizes, colours and spacing from its description node, then its cells. */
void ui_table_init(Window *window, s32 node) {
    char *name;
    s32 id;

    ui_widget_init(window);
    window->methods = ui_table_vtable;
    ui_table_set_defaults(window);
    name = NULL;
    ui_read_string_attribute(window->node, str_selectable_7, &name);
    if (name != NULL && libc_strcmp(name, str_false_6) == 0) {
        window->is_selectable = 0;
    }
    ui_read_int_attribute(window->node, str_num_cols, &window->column_count);
    if (window->column_count == 0) {
        ui_read_int_attribute(window->node, str_num_total_cols, &window->column_count);
    }
    if (window->column_count <= 0) {
        assert_fail(str_grid_tag_cpp, 0xE5);
    }
    ui_read_int_attribute(window->node, str_num_vis_cols, &window->visible_column_count);
    ui_read_int_attribute(window->node, str_num_locked_cols, &window->locked_column_count);
    if (window->visible_column_count > 0) {
        window->visible_column_count = window->column_count < window->visible_column_count ? window->column_count : window->visible_column_count;
    } else {
        window->visible_column_count = window->column_count;
    }
    if (window->visible_column_count <= 0 || window->column_count <= 0) {
        assert_fail(str_grid_tag_cpp, 0xF2);
    }
    ui_table_alloc_column_order(window);
    if (window->fF0 == NULL) {
        assert_fail(str_grid_tag_cpp, 0xF8);
    }
    ui_read_int_attribute(window->node, str_num_vis_rows, &window->max_visible_rows);
    ui_read_int_attribute(window->node, str_num_total_rows, &window->row_count);
    window->visible_row_count = window->row_count < window->max_visible_rows ? window->row_count : window->max_visible_rows;
    if (window->visible_row_count != 0) {
        if (window->visible_row_count < 0) {
            assert_fail(str_grid_tag_cpp, 0x109);
        }
    }
    if (ui_read_bool_attribute(window->node, str_vertical_wrap_enabled, &window->vertical_wrap_enabled) == 0) {
        window->vertical_wrap_enabled = 0;
    }
    if (ui_read_bool_attribute(window->node, str_side_wrap_enabled, &window->side_wrap_enabled) == 0) {
        window->side_wrap_enabled = 0;
    }
    ui_read_string_attribute(window->node, str_class_11, window->style_class);
    window->tool_tip_tag_name = xml_node_attribute(node, str_tool_tip_tag_name_2);
    window->tool_tip = xml_node_attribute(node, str_tool_tip_2);
    ui_read_float_attribute(window->node, str_col_width, &window->column_width);
    if (!(window->column_width > 0.0f)) {
        assert_fail(str_grid_tag_cpp, 0x122);
    }
    ui_read_float_attribute(window->node, str_row_height, &window->row_height);
    if (!(window->row_height > 0.0f)) {
        assert_fail(str_grid_tag_cpp, 0x125);
    }
    ui_read_int_attribute(window->node, str_cell_font_size, &window->cell_font_size);
    ui_read_mode_attribute(window->node, str_cell_align, &window->cell_alignment);
    ui_read_color_attribute(window->node, str_text_color_9, &window->text_color);
    ui_read_color_attribute(window->node, str_line_color_8, &window->line_color);
    ui_read_color_attribute(window->node, str_fill_color_7, &window->fill_color);
    ui_read_color_attribute(window->node, str_highlight_text_color_6, &window->highlight_text_color);
    ui_read_color_attribute(window->node, str_highlight_line_color_6, &window->highlight_line_color);
    ui_read_color_attribute(window->node, str_highlight_fill_color_6, &window->highlight_fill_color);
    ui_read_int_attribute(window->node, str_border_width, &window->border_width);
    ui_read_int_attribute(window->node, str_border_height, &window->border_height);
    ui_read_color_attribute(window->node, str_border_line_color, &window->border_line_color);
    ui_read_color_attribute(window->node, str_border_fill_color, &window->border_fill_color);
    ui_read_color_attribute(window->node, str_border_highlight_line_color, &window->border_highlight_line_color);
    ui_read_color_attribute(window->node, str_border_highlight_fill_color, &window->border_highlight_fill_color);
    ui_read_string_attribute(window->node, str_border_class, &window->border_class);
    id = web_ui_next_element_id++;
    window->f104 = id;
    ui_read_float_attribute(window->node, str_vertical_scrollbar_width, &window->vertical_scrollbar_width);
    ui_read_float_attribute(window->node, str_horizontal_scrollbar_height, &window->horizontal_scrollbar_height);
    ui_read_string_attribute(window->node, str_scrollbar_class, &window->f16C);
    ui_table_alloc_cells(window);
    ui_table_parse_elements(window);
    ui_table_select_first_cell(window);
    if (window->fE8 < 0 || window->column_count < window->fE8) {
        window->fE8 = 0;
    }
    if (ui_read_bool_attribute(window->node, str_grid_is_modal, &window->f178) == 0) {
        window->f178 = 0;
    }
    if (window->f178 == 0) {
        window->is_navigating_cells = 1;
    }
}
