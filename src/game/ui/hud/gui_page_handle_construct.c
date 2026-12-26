#include "common.h"
#include "names/game.h"

/* Clears the page pointer of a page handle and returns the handle. */
s32 *gui_page_handle_construct(s32 *page) {
    *page = 0;
    return page;
}
