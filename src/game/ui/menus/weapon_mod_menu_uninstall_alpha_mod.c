#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 weapon_mod_menus_short[];
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 weapon_menu_slot_get_weapon(s32);
extern s32 alpha_mod_uninstall(s32, s32, s32, s32);
extern s32 alpha_mod_installed_count(s32, s32, s32);
extern void weapon_mod_menu_fill_mod_slots(void);
extern void ui_box_set_corners(s32, s32, s32);
extern s32 ui_box_clear_corners(s32, s32);
extern void weapon_mod_menu_unhighlight_alpha_mod(void);
extern void weapon_mod_menu_highlight_alpha_mod(void);
extern void ui_play_sound(s32);

/* Takes the alpha mod under the cursor off the selected weapon; on success it refreshes the mod
   widgets, plays sound 0x14 and requests redraws. */
void weapon_mod_menu_uninstall_alpha_mod(void) {
    s32 context = gui_context_current();
    u8 *menu = weapon_mod_menus_short + context * 0x74;
    void *hero = local_hero_get(context);
    s32 weapon = weapon_menu_slot_get_weapon(*(s32 *)(menu + 0xC));
    s32 cursor = *(s32 *)(menu + 0x18);
    s32 mod = cursor + 1;
    if (alpha_mod_uninstall(*(s32 *)((u8 *)hero + 0x26E4), weapon, mod, 1) != 0) {
        weapon_mod_menu_fill_mod_slots();
        if (menu[0x62] == 0) {
            if ((s8)menu[0x58] <= 0) {
                menu[0x62] = 1;
                ui_box_set_corners(context, 3, 1);
                ui_box_clear_corners(context, 2);
            } else if (alpha_mod_installed_count(*(s32 *)((u8 *)hero + 0x26E4), weapon, mod) <= 0) {
                cursor = (s8)menu[0x58] - 1;
            }
        }
        weapon_mod_menu_unhighlight_alpha_mod();
        *(s32 *)(menu + 0x18) = cursor;
        weapon_mod_menu_highlight_alpha_mod();
        ui_play_sound(0x14);
        *(s32 *)(menu + 8) |= 0x32;
    }
}
