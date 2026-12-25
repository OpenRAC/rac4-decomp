#include "common.h"
#include "names/game.h"

/* Returns the screen place being run (+0x1C4), or -1 outside screen callbacks. */
s32 gui_page_current_place(u8 **page) {
    return *(s32 *)(*page + 0x1C4);
}
