#include "common.h"
#include "names/levels.h"

extern void func_L00_006FF698(s32, s32, s32);
extern s16 func_L00_006FF700(s32, s32);
extern s32 func_L00_006FF8E8(s32);
extern s32 func_L00_00700708(s32, s32);

/* Fills the ammo of the hero's 20 weapons to the maximum, for each that is owned and needs ammo. */
void hero_refill_weapon_ammo(char *hero) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (func_L00_00700708(*(s32 *)(hero + 0x26E4), i) != 0) {
            if (func_L00_006FF8E8(i) == 0) {
                func_L00_006FF698(*(s32 *)(hero + 0x26E4), i, func_L00_006FF700(*(s32 *)(hero + 0x26E4), i));
            }
        }
    }
}
