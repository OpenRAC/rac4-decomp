#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u16 saved_ammo[2][32];
    s32 saved_weapon[2];
    s32 loaned_weapon[2];
    u8 disabled;
} WeaponLoanState;

extern void func_005D76A8(s32, s32, s32);
extern u8 *func_006658C0(s32);
extern s32 func_L00_006CB868(void *, s32);
extern s32 deferred_callback_slots_add(void *a, void *b, s32 c, void *d, void *e);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void weapon_loan_restore(void);
extern s32 weapon_loan_moby;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 *hero_count_ptr;
extern s32 mission_fade_callback_count_short;
extern s32 mission_fade_callbacks_short;
extern s32 D_222CF0;
extern s32 D_222D00;

/* Starts the weapon loan: registers `weapon_loan_restore` to restore the loadout, then, unless
   disabled, saves and zeroes each player's 32 weapon ammo counts and remembers the equipped
   weapon. */
/* Per-player setup: registers two tables, then copies and clears each slot's halfwords while the linked block is idle. */
void weapon_loan_start(u8 *moby) {
    WeaponLoanState *vars;
    u8 *hero;
    u8 *saved_ammo;
    s32 i;
    s32 j;
    s32 k;
    s32 off;

    vars = *(WeaponLoanState **)(moby + 0xAC);
    weapon_loan_moby = (s32)moby;
    moby_set_state_level(moby, 1, -1);
    deferred_callback_slots_add(&mission_fade_callback_count_short, &mission_fade_callbacks_short, 4, (void *)weapon_loan_restore, moby);
    deferred_callback_slots_add(&D_222CF0, &D_222D00, 4, (void *)weapon_loan_restore, moby);
    if (vars->disabled != 0) {
        return;
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        hero = func_006658C0(i);
        saved_ammo = (u8 *)((i << 6) + (u32)vars);
        off = 0;
        k = 31;
        do {
            *(u16 *)saved_ammo = *(u16 *)(*(u8 **)(hero + 0x26E4) + off + 0xA32);
            saved_ammo += 2;
            *(u16 *)(*(u8 **)(hero + 0x26E4) + off + 0xA32) = 0;
            k--;
            off += 0x44;
        } while (k >= 0);
        func_L00_006CB868(hero, 1);
        *(s32 *)(hero + 0x24B0) = 0;
        vars->saved_weapon[i] = *(s32 *)(hero + 0x2318);
        vars->loaned_weapon[i] = -1;
    }
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        for (j = 0; j < *hero_count_ptr; j++) {
            func_005D76A8(j, 8, 0);
        }
    }
}
