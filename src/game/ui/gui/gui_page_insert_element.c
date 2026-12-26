/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_element_table_insert(s32, s32, s32);

/* Registers element `element` under id element_id in the page's element table. */
s32 gui_page_insert_element(s32 *page, s32 element, s32 element_id) {
    return gui_element_table_insert(*page + 0x1CC, element_id, element);
}
