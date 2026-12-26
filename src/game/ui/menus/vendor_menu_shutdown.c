#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32 arg0);
extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_detach(s32 slot, s32 offset, s32 id, s32 mode);
extern void vendor_menu_release_gui(void);
extern s32 vendor_menu_widgets_short;
extern u8 vendor_menu_short[];

/* Frees the five pending entries of the table at `vendor_menu_short`, then calls the setup functions. */
void vendor_menu_shutdown(void) {
    u8 *base;

    ui_box_detach(0, 0, vendor_menu_widgets_short, 0);
    vendor_menu_release_gui();
    base = vendor_menu_short;
    if (*(s32 *)(base + 0x138C) != 0) {
        asset_cache_release_handle(*(s32 *)(base + 0x138C));
        *(s32 *)(base + 0x138C) = 0;
    }
    if (*(s32 *)(base + 0x1390) != 0) {
        asset_cache_release_handle(*(s32 *)(base + 0x1390));
        *(s32 *)(base + 0x1390) = 0;
    }
    if (*(s32 *)(base + 0x1394) != 0) {
        asset_cache_release_handle(*(s32 *)(base + 0x1394));
        *(s32 *)(base + 0x1394) = 0;
    }
    if (*(s32 *)(base + 0x1398) != 0) {
        asset_cache_release_handle(*(s32 *)(base + 0x1398));
        *(s32 *)(base + 0x1398) = 0;
    }
    if (*(s32 *)(base + 0x139C) != 0) {
        asset_cache_release_handle(*(s32 *)(base + 0x139C));
        *(s32 *)(base + 0x139C) = 0;
    }
    ui_menu_enter_pending_page(0);
}
