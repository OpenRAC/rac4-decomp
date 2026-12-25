/* cflags: -mno-split-addresses */
#include "common.h"

extern u8 *func_006658C0(s32);
extern s32 func_L00_006CB868(void *, s32);
extern void func_L00_006FF698(s32, s32, s32);
extern s32 func_L00_006FF700(s32, s32);
extern void func_L01_004AF530();
extern s32 D_0021E824;
extern s32 D_0021E828;

typedef struct {
    u8 pad0[0x88];
    s32 loaned_weapon[2];
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *vars;
} Type1;

/* Gives a player a loaned weapon with the given ammo (-1 keeps the current amount). If the
   player already has that loan the ammo is added; otherwise the previous loan is taken back and
   the new weapon is equipped. */
void func_L01_004AF620(Type1 *controller, s32 player, s32 weapon, s32 ammo) {
    Type2 *vars;
    u8 *hero;
    s32 inventory;
    s32 other_player;
    s32 current_ammo;
    s32 total_ammo;

    if (controller == 0) {
        return;
    }
    vars = controller->vars;
    hero = func_006658C0(player);
    other_player = (player ^ 1) & 1;
    inventory = *(s32 *)(hero + 0x26E4);
    if (ammo == -1) {
        ammo = func_L00_006FF700(inventory, weapon);
    }
    if (vars->loaned_weapon[player] == weapon || (D_0021E824 == 0 && D_0021E828 == 1 && vars->loaned_weapon[other_player] == weapon)) {
        current_ammo = func_L00_006FF700(inventory, weapon);
        total_ammo = func_L00_006FF700(inventory, weapon) + ammo;
        func_L00_006FF698(inventory, weapon, current_ammo < total_ammo ? current_ammo : total_ammo);
    } else {
        if (vars->loaned_weapon[player] != -1) {
            if (D_0021E824 == 0 && D_0021E828 == 1) {
                if (vars->loaned_weapon[other_player] != vars->loaned_weapon[player]) {
                    func_L01_004AF530(controller, player);
                }
            } else {
                func_L01_004AF530(controller, player);
            }
        }
        func_L00_006FF698(inventory, weapon, ammo);
        func_L00_006CB868(hero, weapon);
        *(s32 *)(hero + 0x3EC) = 0, vars->loaned_weapon[player] = weapon;
    }
}
