#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 a, b, c, selection;
    char tail[0x64];
} State;
extern State weapon_mod_menus[];
extern s32 gui_context_current(void), weapon_menu_slot_get_weapon(s32);
extern char *local_hero_get(s32);
extern s32 weapon_get_omega_mod(void *, s32), omega_mod_is_owned(void *, s32), omega_mod_allows_weapon(s32, s32);
extern u32 ui_palette_get_color(s32, s32);
/* Returns the color for omega mod choice: a special color when it is the one on the selected
   weapon, gray when it is 0 or can be applied, and darker gray otherwise. */
u32 weapon_mod_menu_omega_mod_color(s32 mod)
{
    s32 context = gui_context_current();
    State *menu = weapon_mod_menus + context;
    char *hero = local_hero_get(context);
    s32 weapon = weapon_menu_slot_get_weapon(menu->selection);
    if (weapon_get_omega_mod(*(void **)(hero + 0x26E4), weapon) == mod)
        return ui_palette_get_color(4, 3);
    if (!mod || (omega_mod_is_owned(*(void **)(hero + 0x26E4), mod) && omega_mod_allows_weapon(weapon, mod)))
        return 0x80808080;
    return 0x80404040;
}
