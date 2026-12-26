/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_grid_tag_cpp[];
extern void assert_fail(char *, s32);

typedef struct UiTable {
    char _p0[0xB8];
    s32 column_count;
    char _pB8[0x8];
    s32 row_count;
    char _pC4[0x4];
    s32 *cell_rows;
    char _pCC[0x14];
    s32 selected_row;
    s32 selected_column;
} UiTable;

/* Returns through out the selected cell (null when no row is selected), and 0 when the table has
   no rows or the selection is out of range. */
s32 ui_table_get_selected_cell(UiTable *table, s32 *out_cell) {
    if (table->cell_rows == 0) {
        assert_fail(str_grid_tag_cpp, 0x597);
    }
    if (table->selected_column < 0 || table->selected_column >= table->column_count) {
        assert_fail(str_grid_tag_cpp, 0x598);
    }
    if (table->selected_row < -1 || table->selected_row >= table->row_count) {
        assert_fail(str_grid_tag_cpp, 0x599);
    }
    if (table->selected_row != -1) {
        *out_cell = table->cell_rows[table->selected_row] + table->selected_column * 0x18;
    } else {
        *out_cell = 0;
    }
    return 1;
}
