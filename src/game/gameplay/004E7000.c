#include "common.h"
#include "names/game.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x12 - 0x4];
    u16 unk12;
    u8 pad14[0x18 - 0x14];
    s32 unk18;
    u16 unk1C;
    u8 pad1E[0x34 - 0x1E];
    u16 unk34;
} Struct_00171B40;

typedef struct {
    u8 pad0[0x26E4];
    s32 unk26E4;
} Struct_unk_26E4;

extern Struct_00171B40 D_00171B40;
extern Struct_unk_26E4 *D_0021EDB8;

extern void func_00461E08(s32 arg0);
extern void func_00461E48(s32 arg0);
extern void func_004692C8(s32, s32);
extern s32 func_0047D368(s32 arg0);
extern void func_0047D3A8(s32 arg0, s32 arg1);
extern void func_0047D448(s32 i, s32 mask);
extern s32 func_004E6FA0(s32 *arg0);
extern Struct_unk_26E4 *local_hero_get(s32 arg0);
extern void func_00522868(void *arg0, s32 arg1);
extern void func_00547A40(s32 a0, s32 a1, s32 a2);
extern s32 weapon_get_ammo(s32, s32);
extern s16 weapon_get_max_ammo(s32 arg0, s32 arg1);
extern void weapon_add_ammo(s32, s32, s32);
extern s32 weapon_is_ammoless(s32 arg0);
extern s32 func_00548DA0(s32, s32);
extern void weapon_give(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void weapon_level_up(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_00549430(s32 arg0, s32 arg1);
extern void alpha_mod_add(s32, s32, s32, s32);
extern void omega_mod_unlock(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_00549F08(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Buys a vendor entry of type, item and price: takes the price, then by type refills ammo,
   grants a weapon or upgrade, unlocks a gadget or selects an unlocked extra. Returns 0 when it
   cannot be bought. */
s32 func_004E7000(s32 *purchase, s32 player_index, s32 variant) {
    Struct_unk_26E4 *hero;
    s32 inventory;
    s32 i;
    s32 max_ammo;
    s32 item_max_ammo;
    s32 price;

    if (!func_004E6FA0(purchase)) {
        return 0;
    }
    if (purchase[0] == 0xC) {
        price = purchase[2];
        D_00171B40.unk1C += price;
    } else {
        D_00171B40.unk0 -= purchase[2];
    }
    hero = D_0021EDB8;
    if (player_index >= 0) {
        hero = local_hero_get(player_index);
    }
    inventory = D_0021EDB8->unk26E4;
    if (hero != NULL) {
        inventory = hero->unk26E4;
    }
    switch (purchase[0]) {
    case 1:
        if (purchase[1] < 0) {
            for (i = 0; i < 20; i++) {
                max_ammo = weapon_get_max_ammo(inventory, i);
                if (func_00548DA0(inventory, i) && !weapon_is_ammoless(i)) {
                    if (weapon_get_ammo(inventory, i) < max_ammo) {
                        weapon_add_ammo(inventory, i, max_ammo - weapon_get_ammo(inventory, i));
                    }
                }
            }
        } else {
            item_max_ammo = weapon_get_max_ammo(inventory, purchase[1]);
            weapon_add_ammo(inventory, purchase[1], item_max_ammo - weapon_get_ammo(inventory, purchase[1]));
        }
        break;
    case 2:
        weapon_give(inventory, purchase[1], 0, 1, 1);
        if (hero != NULL) {
            func_00522868(hero, purchase[1]);
            func_00547A40(player_index, purchase[1], -1);
        }
        if (purchase[1] == 16) {
            func_0047D368(8);
        }
        break;
    case 3:
        weapon_level_up(inventory, purchase[1], 0, 0, 0, 0);
        if (hero != NULL) {
            func_00522868(hero, purchase[1]);
        }
        break;
    case 4:
        alpha_mod_add(inventory, purchase[1], -1, 0);
        break;
    case 5:
        omega_mod_unlock(inventory, purchase[1], -1, 0);
        break;
    case 6:
        func_00549F08(inventory, purchase[1], -1, 0);
        break;
    case 7:
        func_00549430(inventory, 1);
        break;
    case 8:
    case 9:
        func_0047D368(purchase[1]);
        if (purchase[1] == 8 && inventory != 0) {
            weapon_give(inventory, 16, 0, 1, 0);
        }
        break;
    case 10:
        func_0047D3A8(purchase[1], 3);
        break;
    case 11:
        func_0047D448(purchase[1], 3);
        break;
    case 12:
        D_00171B40.unk18 |= 1 << purchase[1];
        if (variant == 0) {
            D_00171B40.unk12 = purchase[1];
            func_00461E08(purchase[1]);
        } else if (variant == 1) {
            D_00171B40.unk34 = purchase[1];
            func_00461E48(purchase[1]);
        }
        break;
    }
    func_004692C8(0, -1);
    return 1;
}
