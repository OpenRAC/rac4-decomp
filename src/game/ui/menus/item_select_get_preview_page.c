/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s32 item_select_get_page(s32);

/* Returns the page of the item select screen that a preview image is shown for, from `item_select_get_page`. */
s32 item_select_get_preview_page(s32 arg0) {
    return item_select_get_page(arg0);
}
