#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

// Calls the callback at +0x10 of the current object's 0x1C-byte `difficulty_menu_screens_short` entry with a zero argument.
extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens_short[];

/* Calls the choice callback of the current player's difficulty screen with 0. */
void difficulty_menu_choose_0(void) {
    u8 *screen = difficulty_menu_screens_short + gui_context_current() * 0x1C;
    ((void (*)(s32))(*(s32 *)(screen + 0x10)))(0);
}
