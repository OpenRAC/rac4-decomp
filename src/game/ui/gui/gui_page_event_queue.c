#include "common.h"
#include "names/game.h"

/* Returns the address of the page's event queue (+0x235C). */
s32 gui_page_event_queue(s32 *page) {
    return *page + 0x235C;
}
