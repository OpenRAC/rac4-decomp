/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 gui_layout_instantiate(s32 *, s32, s32);
s32 gui_set_page_root(s32, s32);
extern s32 D_221700;

/* Instantiates gui layout type 0x18 and stores it in context slot 6. */
void func_004AFDF8(void) {
    gui_layout_instantiate(&D_221700, 0x18, -1);
    gui_set_page_root(6, D_221700);
}
