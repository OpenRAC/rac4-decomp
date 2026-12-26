#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
    s32 f8;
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

/* Empties a player's pause menu item list. */
void pause_menu_clear_items(s32 player) {
    PauseMenuState *menu = pause_menu_states + player;
    menu->item_count = 0;
}
