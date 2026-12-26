#include "common.h"
#include "names/levels.h"

/* Stores a value at +0x2678 of the GUI page held by the handle and returns the page. */
s32 gui_page_set_load_slot_level(char **page_handle,s32 value) {
    char *page = *page_handle;
    *(s32 *)(page + 9848) = value;
    return (s32)page;
}
