#include "common.h"
#include "names/game.h"

/* Returns the page's instance index (+0x1C8). */
s32 gui_page_index(u8 **page) {
    return *(s32 *)(*page + 0x1C8);
}
