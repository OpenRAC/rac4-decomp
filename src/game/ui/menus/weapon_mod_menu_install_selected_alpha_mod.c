#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 weapon_menu_slot_get_weapon(s32);
extern void ui_play_sound(s32);
extern void weapon_mod_menu_fill_mod_slots(void);
extern void weapon_mod_menu_highlight_alpha_mod(void);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 alpha_mod_install(s32, s32, s32);
extern u8 weapon_mod_menus_short[];

/* Installs the alpha mod under the cursor on the selected weapon. On success it refreshes the
   mod slots, plays sound 0x14 and requests redraws; otherwise it plays sound 4. */
void weapon_mod_menu_install_selected_alpha_mod(void) {
    s32 result = 0;
    s32 index = gui_context_current();
    u8 *entry = weapon_mod_menus_short + index * 0x74;
    void *object = local_hero_get(index);
    if (alpha_mod_install(*(s32 *)((u8 *)object + 0x26E4), weapon_menu_slot_get_weapon(*(s32 *)(entry + 0xC)), *(s32 *)(entry + 0x18) + 1) != 0) {
        result = 1;
        weapon_mod_menu_fill_mod_slots();
    }
    if (result != 0) {
        ui_play_sound(0x14);
        weapon_mod_menu_highlight_alpha_mod();
        *(s32 *)(entry + 8) |= 0x32;
    } else {
        ui_play_sound(4);
    }
}
