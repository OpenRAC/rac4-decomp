/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiTableColumn {
    u8 pad0[0x8];
    s32 tooltip;
    u8 pad1[0x20 - 0xC];
} UiTableColumn;

typedef struct UiTable {
    u8 pad0[0x78];
    s32 tooltip;
    u8 pad1[0xB8 - 0x7C];
    s32 column_count;
    u8 pad2[0xCC - 0xBC];
    s32 cell_rows;
    UiTableColumn *columns;
    u8 pad3[0xE4 - 0xD4];
    s32 selected_row;
    s32 selected_column;
    u8 pad4[0x178 - 0xEC];
    s32 requires_activation;
    s32 is_activated;
} UiTable;

extern s32 ui_table_get_selected_cell(void *list, void *out);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_grid_tag_cpp[];

/* Returns the current entry's value: f78 when f178 is set without f17C, else the indexed or looked-up record's f8, reporting a bad index or a missing record. */
s32 ui_table_get_selected_value(UiTable *arg0) {
    UiTableColumn *rec = 0;
    UiTableColumn *p;
    s32 idx;

    if (arg0->requires_activation != 0 && arg0->is_activated == 0) {
        return arg0->tooltip;
    }
    if (arg0->selected_row == -1) {
        idx = arg0->selected_column;
        if (arg0->column_count < idx || idx < 0) {
            assert_fail(str_grid_tag_cpp, 0x643);
            return 0;
        }
        p = (UiTableColumn *)((idx << 5) + (s32)arg0->columns);
    } else {
        if (arg0->cell_rows == 0) {
            return 0;
        }
        ui_table_get_selected_cell(arg0, &rec);
        p = rec;
        if (p == 0) {
            assert_fail(str_grid_tag_cpp, 0x658);
            return 0;
        }
    }
    return p->tooltip;
}
