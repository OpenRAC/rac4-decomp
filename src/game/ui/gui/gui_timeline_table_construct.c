/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_timeline_table_clear(s32);
s32 gui_table_ref_construct();

/* Constructs and clears the page's second, 48-entry table and returns it. */
s32 gui_timeline_table_construct(s32 table) {
    gui_table_ref_construct();
    gui_timeline_table_clear(table);
    return table;
}
