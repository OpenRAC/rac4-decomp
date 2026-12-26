#include "common.h"
#include "names/game.h"

/* Stores the root element slot (+0x2678) that layouts loaded by event are placed in. */
void gui_page_set_load_slot(u8 **page, s32 slot) {
    *(s32 *)(*page + 0x2678) = slot;
}
