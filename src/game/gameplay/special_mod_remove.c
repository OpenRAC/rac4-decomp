#include "common.h"
#include "names/game.h"

extern void special_mod_add(s32, s32, s32, s32);
extern s32 weapon_get_special_mod(void);

/* Takes the equipped special mod off a weapon and, when asked, puts it back into the owned
   slots. Returns 0 if the weapon has none. */
s32 special_mod_remove(s32 inventory, s32 weapon, s32 return_mod) {
    s32 mod;
    s32 offset;

    mod = weapon_get_special_mod();

    if ((u32)(mod - 1) >= 6U) {
        return 0;
    }

    offset = weapon * 0x44;
    *(u8 *)((u32)inventory + offset + 0xA40) = 0;

    if (return_mod != 0) {
        special_mod_add(inventory, mod, -1, 0);
    }

    return 1;
}
