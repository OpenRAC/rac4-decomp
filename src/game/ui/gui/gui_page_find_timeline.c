/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_timeline_table_find(s32);

/* Looks up a timeline in the page's second table (+0x21D4) by the id passed through in the
   second argument. */
void *gui_page_find_timeline(s32 *page) {
    return gui_timeline_table_find(*page + 0x21D4);
}
