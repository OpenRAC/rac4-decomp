/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void *gui_page_find_element(s32 *, s32);

/* Returns 1 when the page holds an element with the id. */
s32 gui_page_has_element(s32 *page, s32 element_id) {
    return gui_page_find_element(page, element_id) != 0;
}
