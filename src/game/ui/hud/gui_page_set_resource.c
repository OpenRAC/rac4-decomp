#include "common.h"
#include "names/game.h"

/* Stores the page's loaded layout data pointer (+0x2674). */
void gui_page_set_resource(u8 **page, s32 resource) {
    *(s32 *)(*page + 0x2674) = resource;
}
