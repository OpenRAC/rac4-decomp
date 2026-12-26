#include "common.h"
#include "names/game.h"

void mod_pickup_popup_show(s32 arg0, s32 arg1, s32 arg2);
extern void *special_mod_def_get(s32 arg0);
void special_mod_equip(s32 arg0, s32 arg1);

/* Puts a special mod (1 to 6) into a free one of its weapon's two owned slots, optionally
   announcing it, and fits it when the last argument is 2 or above. */
void special_mod_add(s32 inventory, s32 mod, s32 popup_slot, s32 equip) {
    s32 i;
    u8 *slot;
    void *temp;

    if ((u32)(mod - 1) >= 6) {
        return;
    }

    temp = special_mod_def_get(mod);
    slot = (u8 *)inventory + (*(u8 *)((u8 *)temp + 0x9) * 0x44);

    for (i = 0; i < 2; i++) {
        if (*(slot + 0xA6C) == 0) {
            *(slot + 0xA6C) = mod;
            if (popup_slot >= 0) {
                mod_pickup_popup_show(*(s16 *)((u8 *)special_mod_def_get(mod) + 0x14), popup_slot, 0xC8);
            }
            if (equip >= 2) {
                special_mod_equip(inventory, mod);
            }
            return;
        }
        slot += 4;
    }
}
