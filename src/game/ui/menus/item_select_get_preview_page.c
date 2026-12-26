/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void item_select_get_page(s32);

/* Returns the page of the item select screen that a preview image is shown for, from `item_select_get_page`. */
void item_select_get_preview_page(s32 arg0) {
    item_select_get_page(arg0);
}
