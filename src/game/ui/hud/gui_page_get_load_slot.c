#include "common.h"
#include "names/game.h"

/* Returns the root element slot (+0x2678) that layouts loaded by event are placed in. */
s32 gui_page_get_load_slot(u8 **page) {
    return *(s32 *)(*page + 0x2678);
}
