/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

void *gui_element_table_find(s32, s32);

/* Looks up arg1 in the table at (*arg0 + 0x1CC); arg1 passes through in $a1. */
void *func_005005E8(s32 *arg0, s32 arg1) {
    return gui_element_table_find(*arg0 + 0x1CC, arg1);
}
