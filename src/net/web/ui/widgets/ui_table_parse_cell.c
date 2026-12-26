/* cflags: @ee296 -O2 -G0 -mno-split-addresses -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x7C];
    s32 f7C;
} UiTable;

typedef struct {
    s32 text;
    s32 href;
    s32 tooltip;
    s32 class_name;
    s32 link_option;
    s32 id;
} UiTableCell;

extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_value(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern void ui_read_enum_attribute(void *arg0, const u8 *arg1, void *arg2);
extern void html_decode_in_place(s8 *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u32 web_ui_next_element_id;
extern u8 str_grid_tag_cpp[];
extern u8 str_class_11[];
extern u8 str_tool_tip_2[];
extern u8 str_href_7[];
extern u8 str_link_option_4[];

/* Fills a cell from an XML node: a running id, attribute strings and the text of its child.
   Returns 0 for a null argument, else 1. */
s32 ui_table_parse_cell(UiTable *arg0, s32 node, UiTableCell *cell) {
    u32 id;
    if (node == 0 || cell == 0) {
        assert_fail((char *)str_grid_tag_cpp, 0x549);
        return 0;
    }
    id = web_ui_next_element_id++;
    cell->id = id;
    cell->class_name = xml_node_attribute((void *)node, str_class_11);
    if (xml_node_has_children((void *)node) == 0) {
        return 1;
    }
    if (xml_node_has_children((void *)node) != 0) {
        cell->text = xml_node_value((void *)xml_node_first_child((void *)node));
    } else {
        cell->text = 0;
    }
    cell->href = xml_node_attribute((void *)node, str_href_7);
    if (arg0->f7C != 0) {
        cell->tooltip = xml_node_attribute((void *)node, str_tool_tip_2);
    }
    if (cell->href != 0) {
        html_decode_in_place((s8 *)cell->href);
    }
    cell->class_name = xml_node_attribute((void *)node, str_class_11);
    cell->link_option = 0;
    ui_read_enum_attribute((void *)node, str_link_option_4, &cell->link_option);
    return 1;
}
