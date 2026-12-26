/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiTable {
    char _p0[0xB4];
    s32 visible_column_count;
    s32 column_count;
    char _pBC[0x30];
    s32 fixed_column_count;
    s32 *column_order;
} UiTable;

extern void assert_fail(char *arg0, s32 arg1);
extern char str_grid_tag_cpp[];

/* Asserts first is in range and the first fEC entries of fF0 are the identity, then fills entries fEC..fB4-1 with i + first - fEC. */
void ui_table_scroll_columns(UiTable *table, s32 first) {
    s32 i;
    s32 v;

    if (first < 0) {
        assert_fail(str_grid_tag_cpp, 0x6CB);
    }
    if (table->column_count - table->visible_column_count + table->fixed_column_count < first) {
        assert_fail(str_grid_tag_cpp, 0x6CC);
    }
    if (table->fixed_column_count > 0) {
        for (i = 0; i < table->fixed_column_count; i++) {
            if (table->column_order[i] != i) {
                assert_fail(str_grid_tag_cpp, 0x6D2);
            }
        }
    }
    for (i = table->fixed_column_count; i < table->visible_column_count; i++) {
        v = i + first;
        if (v - table->fixed_column_count >= table->column_count) {
            assert_fail(str_grid_tag_cpp, 0x6D8);
        }
        table->column_order[i] = v - table->fixed_column_count;
    }
}
