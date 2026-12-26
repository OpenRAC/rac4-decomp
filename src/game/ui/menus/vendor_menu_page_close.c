#include "common.h"
#include "names/game.h"

extern void ui_play_sound(s32 arg0);
extern void func_004C8418(void);
extern void sound_stop_by_index(s32 arg0, s32 arg1);

// Calls func_004C8418, then `ui_play_sound`(6), then `sound_stop_by_index`(0x1E, 0).
void vendor_menu_page_close(void) {
    func_004C8418();
    ui_play_sound(6);
    sound_stop_by_index(0x1E, 0);
}
