#include "common.h"
#include "names/levels.h"

extern void mp_menu_scrollbar_place(s32, s32,s32, s32,s32, s32,s32, s32);
/* Passes first, visible and total to `mp_menu_scrollbar_place` with five widget ids built from the
   menu's id base, using one set when flag is set and another when clear; probably updates a
   list's scroll bar. */
void mp_ladder_screen_update_scrollbar(u8 *menu, s32 flag, s32 first, s32 visible, s32 total) {
    s32 id_base = *(s32 *)(menu + 0x240);
    s32 d = flag ? 0x1A : 7;
    s32 e = flag ? 0x1B : 8;
    s32 f = flag ? 0x19 : 6;
    s32 g = flag ? 0x18 : 5;
    s32 h = flag ? 0x16 : 3;
    mp_menu_scrollbar_place(first, visible, total, id_base | d, id_base | e, id_base | f, id_base | g, id_base | h);
}
