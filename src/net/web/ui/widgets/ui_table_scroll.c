/* cflags: @ee296 -O1 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct UiTable UiTable;
struct UiTable {
    char _p0[0xBC];
    s32 filled_row_count;
    char _pC0[0x4];
    s32 row_count;
    s32 first_visible_row;
};

/* Moves the first visible row up (direction -1) or down (direction 1) by the given amount,
   clamped to the rows. */
void ui_table_scroll(UiTable *table, s32 direction, s32 amount) {
    if (direction == -1) {
        s32 v = table->first_visible_row - amount;
        if (v < 0) {
            v = 0;
        }
        table->first_visible_row = v;
    } else if (direction == 1) {
        s32 v = table->first_visible_row;
        s32 b = table->filled_row_count;
        s32 c = table->row_count;
        s32 lim;
        v += amount;
        lim = c - b;
        table->first_visible_row = v < lim ? v : lim;
    }
}
