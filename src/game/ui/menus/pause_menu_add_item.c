/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    Type2 f194[8];
    s32 f1F4;
} Type1;

extern Type1 pause_menu_states[];
/* Appends an item with a label, a callback and an enabled flag to a player's pause menu list. */
void pause_menu_add_item(int player, int label, int callback, int enabled) {
    Type1 *menu = &pause_menu_states[player];
    menu->f194[menu->f1F4].f0 = enabled;
    menu->f194[menu->f1F4].f8 = callback;
    menu->f194[menu->f1F4].f4 = label;
    menu->f1F4++;
}
