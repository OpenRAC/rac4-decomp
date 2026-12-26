#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens_short[];

// Call the callback stored at +0x10 of the current owner's 0x1C-byte entry with the argument 1.
void difficulty_menu_choose_1(void) {
    u8 *entry = difficulty_menu_screens_short + gui_context_current() * 0x1C;
    void (*fn)(s32) = *(void (**)(s32))(entry + 0x10);
    fn(1);
}
