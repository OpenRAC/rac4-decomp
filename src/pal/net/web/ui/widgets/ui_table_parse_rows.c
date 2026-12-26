/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct UiTableOwnRow UiTableOwnRow;
struct UiTableOwnRow {
    f32 height;
    s32 f4;
    s32 class_name;
    s32 fC;
    s32 cells;
    s32 text_color;
};

typedef struct UiElementContext UiElementContext;
struct UiElementContext {
    u8 pad0[0x8];
    s32 heap;
};

typedef struct UiTableRowSlot UiTableRowSlot;
struct UiTableRowSlot {
    f32 f0;
    f32 f4;
    const char *f8;
    u32 fC;
};

typedef struct UiTable UiTable;
struct UiTable {
    u8 pad0[0x80];
    UiElementContext *context;
    u8 pad84[0x34];
    s32 column_count;
    u8 padBC[0x4];
    s32 visible_row_count;
    s32 row_count;
    u8 padC8[0xC];
    UiTableRowSlot *row_slots;
    UiTableOwnRow *own_row;
    u8 padDC[0x4];
    f32 default_row_height;
};

extern s32 web_get_heap(void);
extern void *heap_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char *arg4);
extern s32 heap_free(s32 object, s32 pointer_word);
extern void ui_table_row_init(UiTable *p, UiTableRowSlot *out);
extern void ui_table_parse_row(UiTable *arg0, s32 node, s32 arg2);
extern s32 xml_node_has_children(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 libc_strcmp(void *arg0, const u8 *arg1);
extern s32 xml_node_next(s32 *arg0);
extern char str_grid_tag_cpp[];
extern u8 str_row[];
extern u8 str_my_record_row[];

/* Allocates table's row table, then reads the "ROW" and "MY_RECORD_ROW" child elements of arg1. */
s32 ui_table_parse_rows(UiTable *table, void *arg1) {
    s32 n;
    s32 i;
    s32 node;
    s32 name;
    UiTableOwnRow *p;
    s32 v;

    n = table->visible_row_count;
    if (n < table->row_count) {
        n = table->row_count;
    }
    if (n > 0) {
        table->row_slots = heap_alloc(web_get_heap(), n << 4, 0, 0x439, str_grid_tag_cpp);
        for (i = 0; i < n; i++) {
            ui_table_row_init(table, &table->row_slots[i]);
        }
    }
    if (xml_node_has_children(arg1) == 0) {
        assert_fail(str_grid_tag_cpp, 0x442);
    }
    for (node = xml_node_first_child(arg1); node != 0; node = xml_node_next((s32 *)node)) {
        name = xml_node_name((void *)node);
        if (name != 0) {
            if (libc_strcmp((void *)name, str_row) == 0) {
                ui_table_parse_row(table, node, 0);
            } else if (libc_strcmp((void *)name, str_my_record_row) == 0) {
                if (table->own_row != 0) {
                    heap_free(table->context->heap, table->own_row->cells);
                    heap_free(table->context->heap, (s32)table->own_row);
                    assert_fail(str_grid_tag_cpp, 0x458);
                }
                table->own_row = heap_alloc(web_get_heap(), 0x18, 0, 0x45C, str_grid_tag_cpp);
                v = (s32)heap_alloc(web_get_heap(), table->column_count * 24, 0, 0x45F, str_grid_tag_cpp);
                p = table->own_row;
                p->text_color = -1;
                p->cells = v;
                p->height = table->default_row_height;
                p->class_name = 0;
                ui_table_parse_row(table, node, 1);
            }
        }
    }
    return 1;
}
