#include "common.h"
#include "names/game.h"

void alpha_mod_add(s32, u8, s32, s32);

/* Empties all ten alpha mod slots of a weapon, optionally returning the mods to the spares.
   Returns 1 if any slot was filled. */
s32 alpha_mods_remove_all(s32 inventory, s32 weapon, s32 return_spare) {
    s32 counter;
    u8 *ptr;
    s32 mod;
    s32 removed = 0;

    ptr = (u8 *)inventory + (weapon * 0x44);

    for (counter = 9; counter >= 0; counter--) {
        mod = *(u8 *)((u8 *)ptr + 0xA44);
        if (mod > 0) {
            *(u8 *)((u8 *)ptr + 0xA44) = 0;
            if (return_spare != 0) {
                alpha_mod_add(inventory, (u8)mod, -1, 0);
            }
            removed = 1;
        }
        ptr += 4;
    }

    return removed;
}
