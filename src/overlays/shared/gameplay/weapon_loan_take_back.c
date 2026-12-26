/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Type4 {
    u8 pad0[0xC0];
    vu0_q forward_axis;
} Type4;

typedef struct Player {
    u8 pad0[0xA0];
    vu0_q world_position;
    u8 padB0[0x2400];
    s32 f24B0;
    u8 pad24B4[0x230];
    u8 *weapon_data;
    u8 pad26E8[0x808];
    Type4 *body_moby;
} Player;

typedef struct WeaponLoanVars {
    u8 pad0[0x88];
    s32 loaned_weapon[1];
} WeaponLoanVars;

typedef struct Moby {
    u8 pad0[0xAC];
    WeaponLoanVars *fAC;
} Moby;

extern void *local_hero_get(s32 arg0);
extern s32 weapon_has_ammo(u8 *arg0, s32 arg1);
extern s16 weapon_get_ammo(u8 *a0, s32 a1);
extern void weapon_set_ammo(u8 *a0, s32 a1, s32 a2);
extern s32 hero_equip_weapon_slot(u8 *p, s32 a);
extern void recent_weapons_clear(int arg0);
extern void weapon_pickup_throw(vu0_q pos, vu0_q dir, s32 item, s32 count);

/* Releases the item held in slot idx: reports it through `weapon_pickup_throw` when the inventory has it, then clears it. */
void weapon_loan_take_back(Moby *obj, s32 idx) {
    WeaponLoanVars *d = obj->fAC;
    Player *p;
    s32 item;

    if (d->loaned_weapon[idx] != -1) {
        p = local_hero_get(idx);
        item = d->loaned_weapon[idx];
        if (weapon_has_ammo(p->weapon_data, item)) {
            vu0_q dir = p->body_moby->forward_axis;
            /* Negate x, y and z (vf0 is the zero vector). */
            __asm__("vsub.xyz %0, $vf0, %0" : "+j"(dir));
            weapon_pickup_throw(p->world_position, dir, item, weapon_get_ammo(p->weapon_data, item));
        }
        weapon_set_ammo(p->weapon_data, item, 0);
        hero_equip_weapon_slot((u8 *)p, 1);
        p->f24B0 = 0;
        d->loaned_weapon[idx] = -1;
        recent_weapons_clear(idx);
    }
}
