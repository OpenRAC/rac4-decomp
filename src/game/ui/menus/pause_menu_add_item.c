/* C adapted from OpenRAC/rac4-decomp pull request #43 (SCES_532.85 reconstruction of the same routine) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 label;
    s32 callback;
} PauseMenuItem;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x194 - 0x14];
    PauseMenuItem items[8];
    s32 item_count;
} PauseMenuState;

extern PauseMenuState pause_menu_states[];
/* Appends an item with a label, a callback and an enabled flag to a player's pause menu list. */
void pause_menu_add_item(int player, int label, int callback, int enabled) {
    PauseMenuState *menu = &pause_menu_states[player];
    menu->items[menu->item_count].enabled = enabled;
    menu->items[menu->item_count].callback = callback;
    menu->items[menu->item_count].label = label;
    menu->item_count++;
}
