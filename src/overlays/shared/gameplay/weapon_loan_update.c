#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_005D7318();
extern u8 *func_006658C0(s32);
extern s32 func_L00_005A00F8(void);
extern void func_L00_0062F820();
extern void func_L00_0062F9A0();
extern s32 func_L00_006CB868(void *, s32);
extern s32 func_L00_006FF6D0(s32, s32);
extern s32 func_L00_006FF8E8(s32);
extern void weapon_loan_start();
extern void weapon_loan_take_back();
extern s32 game_state;
extern s32 *hero_count_ptr;

/* Updates the weapon loan controller each frame: for every player, keeps the loaned weapon
   equipped and takes it back through `weapon_loan_take_back` once it has no ammo left; does nothing
   while disabled, in game state 2 or while func_L00_005A00F8 is true. */
void weapon_loan_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 i;
    s32 *loaned;

    if (moby[0x20] == 0) weapon_loan_start();
    if (vars[0x90] != 0) return;
    if (game_state == 2) return;
    if (func_L00_005A00F8() != 0) return;
    for (i = 0; i < *hero_count_ptr; i++) {
        s32 weapon;
        u8 *hero;
        loaned = (s32 *)(vars + 0x88) + i;
        func_L00_0062F820(i);
        func_005D7318(i, 1);
        weapon = *loaned;
        hero = func_006658C0(i);
        if (weapon != -1) {
            func_L00_0062F9A0(i, *loaned, 0);
            if (func_L00_006FF8E8(weapon) == 0) {
                if (func_L00_006FF6D0(*(s32 *)(hero + 0x26E4), weapon) <= 0) {
                    weapon_loan_take_back(moby, i);
                }
            }
        } else if (*(s32 *)(hero + 0x24B0) != 0) {
            *(s32 *)(hero + 0x24B0) = 0;
            if (*(s32 *)(hero + 0x2318) != 1) func_L00_006CB868(hero, 1);
        }
    }
}
