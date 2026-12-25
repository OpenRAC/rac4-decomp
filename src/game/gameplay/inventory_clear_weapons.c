#include "common.h"
#include "names/game.h"

extern void weapon_remove(s32 arg0, s32 arg1);
extern s32 func_0054A708(s32 arg0, s32 arg1);

/* Removes the mods of all weapons, then removes weapons 1 to 19. The last argument says whether
   removed mods go back to the spares. */
void inventory_clear_weapons(s32 inventory, s32 arg1, s32 return_mods) {
    s32 weapon;

    func_0054A708(inventory, return_mods);
    weapon = 1;
    do {
        weapon_remove(inventory, weapon);
        weapon++;
    } while (weapon < 0x14);
}
