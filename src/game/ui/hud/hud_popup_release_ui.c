#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0xE4];
    s32 fE4;
    s32 fE8;
} Type1;
extern void ui_overlays_forget(s32 arg0, s32 arg1);
extern void ui_plate_hide(s32 player, s32 index);
extern s32 gui_context_current(void);
extern s32 gui_release_page_root(s32 arg0);
extern Type1 hud_popups_short[];

/* Clear the pending pair for the current slot, then run the slot's reset call. */
void hud_popup_release_ui(void) {
    s32 id = gui_context_current();

    if (hud_popups_short[id].fE4 != 0 || hud_popups_short[id].fE8 != 0) {
        hud_popups_short[id].fE4 = 0;
        hud_popups_short[id].fE8 = 0;
        ui_plate_hide(id, 0);
    }
    gui_release_page_root(0x16);
    ui_overlays_forget(gui_context_current(), 0x20);
}
