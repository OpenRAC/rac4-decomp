#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct WeaponModMenu WeaponModMenu;
struct WeaponModMenu {
    char _p0[0x8];
    s32 dirty_flags;
    char _pC[0x5C];
    s32 f68;
    s32 f6C;
    s32 f70;
};

extern s32 message_voice_stop(void);
extern void asset_cache_release_handle(s32 arg0);
extern void ui_menu_enter_pending_page(s32 arg0);
extern void ui_box_detach(s32, s32, s32, s32);
extern void weapon_mod_menu_release_gui(void);
extern s32 gui_context_current(void);
extern s32 D_00221880;
extern s32 D_00221888;
extern WeaponModMenu weapon_mod_menus[];

/* Resets the current context's weapon mod screen: detaches its four bindings, frees its three
   images and closes the screen. */
void weapon_mod_menu_shutdown(void) {
    s32 context;
    WeaponModMenu *menu;

    message_voice_stop();
    context = gui_context_current();
    menu = &weapon_mod_menus[context];
    menu->dirty_flags = 0;
    ui_box_detach(context, 0, D_00221880, 0);
    ui_box_detach(context, 1, D_00221880, 0);
    ui_box_detach(context, 2, D_00221888, 0);
    ui_box_detach(context, 3, D_00221888, 0);
    weapon_mod_menu_release_gui();
    if (menu->f70 != 0) {
        asset_cache_release_handle(menu->f70);
        menu->f70 = 0;
    }
    if (menu->f68 != 0) {
        asset_cache_release_handle(menu->f68);
        menu->f68 = 0;
    }
    if (menu->f6C != 0) {
        asset_cache_release_handle(menu->f6C);
        menu->f6C = 0;
    }
    ui_menu_enter_pending_page(context);
}
