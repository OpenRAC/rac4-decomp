#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_plate_hide(s32 arg0, s32 arg1);
extern void gui_release_page_root(s32 arg0);

extern s32 hud_popup_shared_short[];

// Clear the pending-state flags in `hud_popup_shared_short` and reset the sound engine.
void hud_popup_shared_release_ui(void) {
    if (hud_popup_shared_short[7] != 0 || hud_popup_shared_short[8] != 0) {
        hud_popup_shared_short[7] = 0;
        hud_popup_shared_short[8] = 0;
        ui_plate_hide(4, 0);
    }
    gui_release_page_root(0x16);
}
