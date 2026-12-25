#include "common.h"
#include "names/pal/game.h"

extern void func_0054B288(void *, s32, s32, s32);
extern s32 func_00549398(void *, s32);
extern s32 func_00549368(void *, s32);
extern void func_00549330(void *, s32, s32);

/* Removes the first alpha mod of a kind from a weapon, optionally returning it to the spares.
   Removing kind 2, which raises maximum ammo, also clamps the ammo. Returns 1 if one was found. */
s32 alpha_mod_uninstall(void *inventory, s32 weapon, s32 mod, s32 return_spare)
{
    u8 *slot;
    s32 offset;
    s32 max_ammo;
    s32 ammo;
    s32 i;

    if ((u32)(mod - 1) >= 8) {
        return 0;
    }
    offset = weapon * 0x44;
    slot = (u8 *)inventory + offset;
    for (i = 0; i < 0xA; i++, slot += 4) {
        if (slot[0xA44] == mod) {
            slot[0xA44] = 0;
            if (return_spare != 0) {
                func_0054B288(inventory, mod, -1, 0);
            }
            if (mod == 2) {
                max_ammo = func_00549398(inventory, weapon);
                ammo = func_00549368(inventory, weapon);
                if (max_ammo < ammo) {
                    func_00549330(inventory, weapon, max_ammo);
                }
            }
            return 1;
        }
    }
    return 0;
}
