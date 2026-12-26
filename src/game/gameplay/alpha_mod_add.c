#include "common.h"
#include "names/game.h"

extern void mod_pickup_popup_show(s16 id, s32 slot, s32 duration);
extern void *alpha_mod_def_get(s32 arg0);
extern s32 alpha_mod_install(s32, s32, s32);

/* Adds one spare alpha mod of a kind (1 to 8). With a popup slot it announces the mod, and with
   a weapon of 2 or above it fits the mod to that weapon. */
void alpha_mod_add(u8 *inventory, s32 mod, s32 popup_slot, s32 weapon) {
    u32 temp_a0;
    u8 *temp_v1;

    temp_a0 = mod - 1;
    if (temp_a0 < 8U) {
        temp_v1 = inventory + 0x21;
        temp_v1 += temp_a0;
        *temp_v1 += 1;
        if (popup_slot >= 0) {
            mod_pickup_popup_show(*(s16 *)((u8 *)alpha_mod_def_get(mod) + 0x20), popup_slot, 0xC8);
        }
        if (weapon >= 2) {
            alpha_mod_install(inventory, weapon, mod);
        }
    }
}
