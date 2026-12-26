#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *func_006658C0(s32);
extern void func_L00_006CB868(void *, s32);
extern s32 *hero_count_ptr;
s32 weapon_loan_moby __attribute__((section(".sdata"))) = 0;

/* Ends the weapon loan: unless disabled, restores each player's 32 saved ammo counts and
   previously equipped weapon. Always returns 1. */
s32 weapon_loan_restore(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 *saved_weapon;
    s32 i;

    weapon_loan_moby = 0;
    if (vars[0x90] != 0) return 1;
    i = 0;
    if (*hero_count_ptr > 0) {
        saved_weapon = (s32 *)(vars + 0x80);
        do {
            u8 *hero = func_006658C0(i);
            u16 *saved_ammo = (u16 *)((i << 6) + (u32)vars);
            s32 off = 0;
            s32 j;

            for (j = 0x1F; j >= 0; j--) {
                *(u16 *)(*(u32 *)(hero + 0x26E4) + off + 0xA32) = *saved_ammo++;
                off += 0x44;
            }
            func_L00_006CB868(hero, *(s32 *)((u32)saved_weapon + (i << 2)));
            i++;
        } while (i < *hero_count_ptr);
    }
    return 1;
}
