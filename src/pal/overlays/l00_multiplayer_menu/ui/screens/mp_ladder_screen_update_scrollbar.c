#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x240];
    u32 flags;
} MenuTileOptions;

extern void mp_menu_scrollbar_place(s32, s32, s32, u32, u32, u32, u32, u32);

/* Passes first, visible and total to `mp_menu_scrollbar_place` with five widget ids built from the
   menu's id base, using one set when flag is set and another when clear; probably updates a
   list's scroll bar. */
void mp_ladder_screen_update_scrollbar(MenuTileOptions *options, s32 alternate, s32 first, s32 visible, s32 total)
{
    u32 flags = options->flags;
    u32 n7 = alternate ? 0x1A : 7;
    u32 n8 = alternate ? 0x1B : 8;
    u32 n6 = alternate ? 0x19 : 6;
    u32 n5 = alternate ? 0x18 : 5;
    u32 n3 = alternate ? 0x16 : 3;
    mp_menu_scrollbar_place(first, visible, total, flags | n7, flags | n8, flags | n6, flags | n5, flags | n3);
}
