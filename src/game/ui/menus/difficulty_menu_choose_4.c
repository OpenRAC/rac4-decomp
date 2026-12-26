#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens_short[];

// Calls the callback stored at +0x10 of the current player's entry (`difficulty_menu_screens_short`, 0x1C bytes per entry) with argument 4.
void difficulty_menu_choose_4(void) {
    u8 *entry = difficulty_menu_screens_short + gui_context_current() * 0x1C;
    ((void (*)(s32))*(s32 *)(entry + 0x10))(4);
}
