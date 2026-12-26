#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_show(s32, s32);
extern void picture_gallery_menu_release(void);
extern u8 picture_gallery_menus_short[];

// Clears the +8 word of the current owner's entry, then runs the three cleanup calls.
void picture_gallery_menu_shutdown(void) {
    s32 owner;
    u8 *entry;

    owner = gui_context_current();
    entry = picture_gallery_menus_short + owner * 0x3AC;
    *(s32 *)(entry + 8) = 0;
    picture_gallery_menu_release();
    ui_box_show(owner, 0);
    ui_menu_enter_pending_page(owner);
}
