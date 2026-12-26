/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *func_006658C0(s32);
extern s32 func_L00_006CB868(void *, s32);
extern void func_L00_006FF698(s32, s32, s32);
extern s32 func_L00_006FF700(s32, s32);
extern void weapon_loan_take_back();
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

typedef struct {
    u8 pad0[0x88];
    s32 loaned_weapon[2];
} WeaponLoanVars;

typedef struct {
    u8 pad0[0xAC];
    WeaponLoanVars *vars;
} Moby;

/* Gives a player a loaned weapon with the given ammo (-1 keeps the current amount). If the
   player already has that loan the ammo is added; otherwise the previous loan is taken back and
   the new weapon is equipped. */
void weapon_loan_give(Moby *controller, s32 player, s32 weapon, s32 ammo) {
    WeaponLoanVars *vars;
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
    if (vars->loaned_weapon[player] == weapon || (multiplayer_match_mode == 0 && coop_campaign_active == 1 && vars->loaned_weapon[other_player] == weapon)) {
        current_ammo = func_L00_006FF700(inventory, weapon);
        total_ammo = func_L00_006FF700(inventory, weapon) + ammo;
        func_L00_006FF698(inventory, weapon, current_ammo < total_ammo ? current_ammo : total_ammo);
    } else {
        if (vars->loaned_weapon[player] != -1) {
            if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
                if (vars->loaned_weapon[other_player] != vars->loaned_weapon[player]) {
                    weapon_loan_take_back(controller, player);
                }
            } else {
                weapon_loan_take_back(controller, player);
            }
        }
        func_L00_006FF698(inventory, weapon, ammo);
        func_L00_006CB868(hero, weapon);
        *(s32 *)(hero + 0x3EC) = 0, vars->loaned_weapon[player] = weapon;
    }
}
