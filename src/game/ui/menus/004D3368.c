/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void gui_id_base_clear(s32 *);

/* Calls `gui_id_base_clear` with its argument. */
void func_004D3368(s32 *arg0) {
    gui_id_base_clear(arg0);
}
