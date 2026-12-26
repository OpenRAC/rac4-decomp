/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_element_table_clear(s32);
s32 gui_table_ref_construct();

/* Constructs and clears an element table and returns it. */
s32 gui_element_table_construct(s32 table) {
    gui_table_ref_construct();
    gui_element_table_clear(table);
    return table;
}
