/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiTableColumn UiTableColumn;
struct UiTableColumn {
    void *text;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 width;
    s32 f14;
    void *link_option;
    s32 align;
};

typedef struct UiTable UiTable;
struct UiTable {
    u8 pad0[0xB8];
    s32 column_count;
    u8 padBC[0x14];
    UiTableColumn *columns;
    u8 padD4[0x8];
    f32 default_column_width;
    u8 padE0[0x44];
    s32 default_column_align;
};

extern s32 web_get_heap(void);
extern UiTableColumn *heap_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char *arg4);
extern void ui_table_parse_column_style(UiTable *arg0, void *arg1);
extern s32 xml_node_has_children(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 libc_strcmp(void *arg0, const u8 *arg1);
extern s32 ui_table_parse_column(UiTable *arg0, void *arg1);
extern s32 xml_node_next(s32 *arg0);
extern char str_grid_tag_cpp[];
extern u8 str_column[];

/* Allocates table's column table, fills its defaults, then reads every "COLUMN" child element of arg1. */
s32 ui_table_parse_columns(UiTable *table, void *arg1) {
    UiTableColumn *p;
    s32 i;
    s32 node;
    s32 name;

    p = heap_alloc(web_get_heap(), table->column_count << 5, 0, 0x4D5, str_grid_tag_cpp);
    table->columns = p;
    for (i = 0; i < table->column_count; i++) {
        p->align = table->default_column_align;
        p->width = table->default_column_width;
        p->text = 0;
        p->link_option = 0;
        p++;
    }
    ui_table_parse_column_style(table, arg1);
    if (xml_node_has_children(arg1) == 0) {
        assert_fail(str_grid_tag_cpp, 0x4E3);
    }
    for (node = xml_node_first_child(arg1); node != 0; node = xml_node_next((s32 *)node)) {
        name = xml_node_name((void *)node);
        if (name != 0 && libc_strcmp((void *)name, str_column) == 0) {
            ui_table_parse_column(table, (void *)node);
        }
    }
    return 1;
}
