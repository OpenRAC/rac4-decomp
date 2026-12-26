/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct UiTableCell UiTableCell;
typedef struct UiTableColumn UiTableColumn;

struct UiTableCell {
    u8 pad0[4];
    s32 href;
    s32 tooltip;
    s32 class_name;
    s32 link_option;
    s32 id;
};

struct UiTableColumn {
    u8 pad0[4];
    s32 href;
    u8 pad8[0x20 - 8];
};

typedef struct {
    u8 pad00[0x10];
    s32 is_selectable;
    u8 pad14[0xB4 - 0x14];
    s32 visible_column_count;
    u8 padB8[0xBC - 0xB8];
    s32 filled_row_count;
    u8 padC0[0xCC - 0xC0];
    UiTableCell **cell_rows;
    UiTableColumn *columns;
    u8 padD4[0xE4 - 0xD4];
    s32 selected_row;
    s32 selected_column;
} UiTable;

/* Look for an occupied slot in the rows, then the fallback array. */
s32 ui_table_select_first_cell(UiTable *a)
{
    s32 i;
    s32 j;
    s32 off;
    s32 k;
    UiTableCell *e;

    for (i = 0; i < a->filled_row_count; i++) {
        j = 0;
        if (j < a->visible_column_count) {
            off = 0;
            do {
                e = (UiTableCell *)((u32)off + (u32)a->cell_rows[i]);
                if (e->href != 0) {
                    a->selected_row = i;
                    a->selected_column = j;
                    return (a->is_selectable = 1);
                }
                off += sizeof(UiTableCell);
            } while (++j < a->visible_column_count);
        }
    }
    for (k = 0; k < a->visible_column_count; k++) {
        if (a->columns[k].href != 0) {
            a->selected_row = -1;
            a->selected_column = k;
            return (a->is_selectable = 1);
        }
    }
    a->is_selectable = 0;
    return 0;
}
