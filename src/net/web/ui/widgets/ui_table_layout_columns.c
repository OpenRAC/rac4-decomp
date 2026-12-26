/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"
typedef struct UiTableColumn { char pad[0x10]; f32 width; f32 x; char pad18[8]; } UiTableColumn;
typedef struct UiTable {
    char pad0[0x18];
    f32 x;
    char pad1C[8];
    f32 width;
    char pad28[0x8C];
    s32 visible_column_count;
    char padB8[0x18];
    UiTableColumn *columns;
    char padD4[0x1C];
    s32 *column_order;
} UiTable;
/* Lays out o->fB4 items in the order of the index list at fF0: each item's offset (f14)
 * is f18 plus the running total, and f24 sums their sizes (f10). */
void ui_table_layout_columns(UiTable *o)
{
    s32 n = o->visible_column_count;
    s32 i = 0;
    o->width = 0.0f;
    if (n > 0) {
        UiTableColumn *items = o->columns;
        s32 *idx = o->column_order;
        do {
            UiTableColumn *it;
            i++;
            it = (UiTableColumn *)((u32)(*idx++ << 5) + (u32)items);
            it->x = o->x + o->width;
            o->width += it->width;
        } while (i < n);
    }
}
