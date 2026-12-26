#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 is_multiplayer;
extern u8 *match_rules;
extern s32 func_L00_006FF6D0(s32, s32);
extern void func_L00_006FF8C8(s32, s32, s32);
extern u8 *func_L00_00700690(s32, s32);

/* Spends ammo of a weapon (-1 means the current one) for the local hero; returns 0 when there is
   not enough, and 1 otherwise, including weapons without ammo or with unlimited ammo on. */
s32 hero_weapon_use_ammo(u8 *hero, s32 weapon, s32 amount) {
    if (hero[0x266D] != 0) {
        if (weapon == -1) {
            weapon = *(s32 *)(hero + 0x2318);
        }
        if (*(s16 *)(func_L00_00700690(weapon, 0) + 0x42) != 0) {
            if (is_multiplayer == 1 && match_rules != 0 && *(s8 *)(match_rules + 0x20) != 0) {
                return 1;
            }
            if (func_L00_006FF6D0(*(s32 *)(hero + 0x26E4), weapon) < amount) {
                return 0;
            }
            func_L00_006FF8C8(*(s32 *)(hero + 0x26E4), weapon, amount);
        }
    }
    return 1;
}
