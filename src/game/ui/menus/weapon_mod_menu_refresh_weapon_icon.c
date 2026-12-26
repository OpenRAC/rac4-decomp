#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct {
    s32 a, b, flags, selection;
    char pad[0x60];
    s32 image;
} State;
typedef struct {
    char pad[0x29];
    u8 label;
} Info;
extern State weapon_mod_menus[];
extern char weapon_mod_menu_weapon_image_assets[];
extern s32 D_00221880;
extern s32 gui_context_current(void), weapon_menu_slot_get_weapon(s32), asset_cache_request(void *, s32), ui_id_offset(s32 *, s32), gui_image_set_source(s32, s32);
extern void *local_hero_get(s32);
extern Info *weapon_def_get(s32, s32);
extern void asset_cache_release_handle(s32);
/* Reloads the image for the selected weapon, attaches it to its widget and clears flag bit 2. */
void weapon_mod_menu_refresh_weapon_icon(void)
{
    s32 context = gui_context_current();
    State *menu;
    char *descriptor;
    local_hero_get(context);
    menu = weapon_mod_menus + context;
    descriptor = weapon_mod_menu_weapon_image_assets + weapon_def_get(weapon_menu_slot_get_weapon(menu->selection), 0)->label * 8;
    if (menu->image) {
        asset_cache_release_handle(menu->image);
        menu->image = 0;
    }
    menu->image = asset_cache_request(descriptor, -1);
    gui_image_set_source(ui_id_offset(&D_00221880, 0x1D), menu->image);
    menu->flags &= ~4;
}
