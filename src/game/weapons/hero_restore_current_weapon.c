#include "common.h"
#include "names/game.h"

extern s32 weapon_get_current(s32 arg0);
extern void hero_equip_weapon_slot(void *arg0, s32 arg1);

/* Clears the override flag at 0x2EE8 and the byte at 0x2666 for a local player, or for any hero
   when force is set; a local player then gets the current weapon registered again. */
void hero_restore_current_weapon(u8 *hero, s32 force) {
    s32 is_local = hero[0x266D] != 0;
    if ((is_local != 0 || force != 0) && *(s32 *)(hero + 0x2EE8) != 0) {
        s32 u = is_local == 1;
        *(s32 *)(hero + 0x2EE8) = 0;
        hero[0x2666] = 0;
        if (u != 0) {
            s32 (*hook)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            hero_equip_weapon_slot(hero, weapon_get_current(hook(hero)));
        }
    }
}
