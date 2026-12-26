#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 challenge_menus[];

/* Returns whether list row index (the selected row when negative) is not a heading (kind 1). */
s32 challenge_menu_row_selectable(s32 index) {
    s32 row;
    u8 *list;
    u8 *base;
    u8 *item;

    row = index;
    base = (u8 *)(gui_context_current() * 0xB30 + (s32)challenge_menus);
    list = base + 0xAB4;
    if (row >= 0) {
        item = *(u8 **)(list + 0x34) + row * 0x18;
    } else {
        row = *(s32 *)(list + 0x54);
        if (row < 0) {
            item = 0;
        } else {
            item = *(u8 **)(list + 0x34) + row * 0x18;
        }
    }
    return *(s32 *)(*(u8 **)(item + 8) + 8) != 1;
}
