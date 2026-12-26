#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Inventory Inventory;
typedef struct Hero {
    u8 prefix[0x26E4];
    Inventory *inventory;
} Hero;
typedef struct State {
    u8 prefix[0xC];
    s32 item;
} State;

extern u8 weapon_mod_menus[];
extern s32 gui_context_current(void);
extern Hero *local_hero_get(s32 context);
extern s32 weapon_menu_slot_get_weapon(s32 item);
extern s32 omega_mod_is_owned(Inventory *inventory, s32 upgrade);
extern s32 omega_mod_allows_weapon(s32 item, s32 upgrade);

/* Returns 1 when upgrade is 0 or when the inventory holds it and it fits the selected weapon. */
s32 weapon_mod_menu_omega_mod_selectable(s32 mod)
{
    s32 result = 0;
    s32 context = gui_context_current();
    State *menu = (State *)((u32)weapon_mod_menus + (u32)context * 0x74u);
    Hero *hero = local_hero_get(context);
    s32 weapon = weapon_menu_slot_get_weapon(menu->item);

    if (mod == 0 ||
        (omega_mod_is_owned(hero->inventory, mod) && omega_mod_allows_weapon(weapon, mod))) {
        result = 1;
    }
    return result;
}
