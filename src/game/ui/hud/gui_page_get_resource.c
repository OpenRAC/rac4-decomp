#include "common.h"
#include "names/game.h"

/* Returns the page's loaded layout data pointer (+0x2674). */
s32 gui_page_get_resource(u8 **page) {
    return *(s32 *)(*page + 0x2674);
}
