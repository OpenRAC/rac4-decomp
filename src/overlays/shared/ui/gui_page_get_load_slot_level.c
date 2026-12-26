#include "common.h"
#include "names/levels.h"

/* Returns the value at +0x2678 of the GUI page held by the handle. */
s32 gui_page_get_load_slot_level(char **page_handle) {
    return *(s32 *)(*page_handle + 9848);
}
