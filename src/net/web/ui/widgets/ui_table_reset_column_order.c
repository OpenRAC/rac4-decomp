/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct UiTable UiTable;
struct UiTable {
    char _p0[0xB4];
    s32 visible_column_count;
    char _pB8[0x38];
    s32 column_order;
};

/* Sets the column order to 0, 1, 2 and so on. */
void ui_table_reset_column_order(UiTable *table) {
    s32 *order;
    s32 i;

    i = 0;
    if (table->visible_column_count > 0) {
        order = table->column_order;
        do {
            *order = i;
            i += 1;
            order += 1;
        } while (i < table->visible_column_count);
    }
}
