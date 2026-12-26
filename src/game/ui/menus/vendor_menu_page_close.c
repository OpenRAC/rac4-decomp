#include "common.h"
#include "names/game.h"

extern void ui_play_sound(s32 arg0);
extern void vendor_menu_set_closing(void);
extern void sound_stop_by_index(s32 arg0, s32 arg1);

// Calls `vendor_menu_set_closing`, then `ui_play_sound`(6), then `sound_stop_by_index`(0x1E, 0).
void vendor_menu_page_close(void) {
    vendor_menu_set_closing();
    ui_play_sound(6);
    sound_stop_by_index(0x1E, 0);
}
