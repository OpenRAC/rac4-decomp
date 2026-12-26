/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void item_select_get_page(s32);

/* Passes its argument to `item_select_get_page`. */
void func_004CCDA0(s32 arg0) {
    item_select_get_page(arg0);
}
