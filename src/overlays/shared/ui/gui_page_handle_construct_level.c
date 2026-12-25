#include "common.h"
#include "names/levels.h"

/* Clears the page pointer of a GUI page handle and returns the handle. */
s32 *gui_page_handle_construct_level(s32 *page_handle) {
    *page_handle = 0;
    return page_handle;
}
