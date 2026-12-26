#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_show(s32, s32);
extern void small_gallery_menu_release(void);
extern s32 gui_context_current(void);
extern u8 small_gallery_menus_short[];

/* Clears the flag word of the current owner's entry, then releases it. */
void small_gallery_menu_shutdown(void) {
    s32 temp_v0;
    u8 *entry;

    temp_v0 = gui_context_current();
    entry = small_gallery_menus_short + temp_v0 * 0x124;
    *(s32 *)(entry + 8) = 0;
    small_gallery_menu_release();
    ui_box_show(temp_v0, 0);
    ui_menu_enter_pending_page(temp_v0);
}
