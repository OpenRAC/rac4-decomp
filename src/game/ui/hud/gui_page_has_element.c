/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void *func_005005E8(s32 *, s32);

/* Returns 1 when the page holds an element with the id. */
s32 gui_page_has_element(s32 *page, s32 element_id) {
    return func_005005E8(page, element_id) != 0;
}
