#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_play_sound(s32 arg0);
extern void vendor_menu_open(void);
extern char vendor_menu_short[];

// Clears two flag bytes and one more byte in `vendor_menu_short`, calls `vendor_menu_open`, then `ui_play_sound`(5).
void vendor_menu_page_open(void) {
    vendor_menu_short[0x13A0] = 0;
    vendor_menu_short[0x13A9] = 1;
    vendor_menu_short[0x13A8] = 0;
    vendor_menu_open();
    ui_play_sound(5);
}
