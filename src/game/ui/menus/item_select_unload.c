#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ItemSelectMenu {
    s32 f0;
    s32 f4;
    s32 dirty_flags;
    s32 picture_image;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 _p20[0x44];
} ItemSelectMenu;

extern void asset_cache_release_handle(s32 arg0);
extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_detach(s32, s32, s32, s32);
extern void item_select_release(void);
extern s32 gui_context_current(void);
extern s32 item_select_gui;
extern ItemSelectMenu item_select_screens[];

// Reset the current owner's entry: clear +8, notify, then free and clear the five handles at +0x10, +0xC, +0x14, +0x18, +0x1C.
void item_select_unload(void) {
    s32 id = gui_context_current();
    ItemSelectMenu *e = &item_select_screens[id];
    e->dirty_flags = 0;
    ui_box_detach(id, 0, item_select_gui, 0);
    item_select_release();
    if (e->f10 != 0) {
        asset_cache_release_handle(e->f10);
        e->f10 = 0;
    }
    if (e->picture_image != 0) {
        asset_cache_release_handle(e->picture_image);
        e->picture_image = 0;
    }
    if (e->f14 != 0) {
        asset_cache_release_handle(e->f14);
        e->f14 = 0;
    }
    if (e->f18 != 0) {
        asset_cache_release_handle(e->f18);
        e->f18 = 0;
    }
    if (e->f1C != 0) {
        asset_cache_release_handle(e->f1C);
        e->f1C = 0;
    }
    ui_menu_enter_pending_page(id);
}
