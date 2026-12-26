/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_get_heap(void);
extern s32 heap_alloc(s32, s32, s32, s32, s32);
extern void ui_table_reset_column_order(void *arg0);
extern void assert_fail(const char *, s32);
extern char str_grid_tag_cpp[];

typedef struct UiTable {
    u8 pad0[0xB4];
    s32 visible_column_count;
    u8 pad1[0x38];
    s32 column_order;
} UiTable;

/* Allocates a block sized by arg0->fB4 words, stores it at fF0, reports failure when it is NULL, then calls `ui_table_reset_column_order`. */
void ui_table_alloc_column_order(UiTable *arg0) {
    s32 v = heap_alloc(web_get_heap(), arg0->visible_column_count << 2, 0, 0x665, (s32)str_grid_tag_cpp);

    arg0->column_order = v;
    if (v == 0) {
        assert_fail(str_grid_tag_cpp, 0x668);
    }
    ui_table_reset_column_order(arg0);
}
