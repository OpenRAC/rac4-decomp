#include "common.h"
#include "names/game.h"

extern s32 weapon_menu_slot_get_weapon(s32 i);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_owned();

/* Fetch the record for the current owner, then call `weapon_is_owned` with its word at 0x26E4 and `weapon_menu_slot_get_weapon`(arg0). */
void weapon_mod_menu_weapon_slot_owned(s32 arg0) {
    void *temp_s0;

    temp_s0 = local_hero_get(gui_context_current());
    weapon_is_owned(*(s32 *)((u8 *)temp_s0 + 0x26E4), weapon_menu_slot_get_weapon(arg0));
}
