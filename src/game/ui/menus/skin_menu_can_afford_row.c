#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 mission_points_earned(s32 arg0);
extern u8 skin_menu_list_short[];

/* Returns whether the entry of the given row (the selected one when negative) has a nonzero kind
   and a price the points cover. */
s32 skin_menu_can_afford_row(s32 row) {
    u8 *b;
    u8 *e;
    u8 *item;
    s32 affordable;

    b = skin_menu_list_short;
    if (row >= 0) {
        e = (u8 *)*(s32 *)(b + 0x34) + row * 0x18;
    } else {
        row = *(s32 *)(b + 0x54);
        e = 0;
        if (row >= 0) e = (u8 *)*(s32 *)(b + 0x34) + row * 0x18;
    }
    item = *(u8 **)(e + 8);
    affordable = 0;
    if (*(s32 *)item != 0) {
        affordable = mission_points_earned(row) >= *(s32 *)(item + 8);
    }
    return affordable;
}
