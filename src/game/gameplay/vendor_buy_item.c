#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 bolts;
    u8 pad4[0x12 - 0x4];
    u16 selected_extra;
    u8 pad14[0x18 - 0x14];
    s32 unlocked_extras;
    u16 unk1C;
    u8 pad1E[0x34 - 0x1E];
    u16 unk34;
} PlayerProgress;

typedef struct {
    u8 pad0[0x26E4];
    s32 inventory;
} Struct_unk_26E4;

extern PlayerProgress player_progress;
extern Struct_unk_26E4 *D_0021EDB8;

extern void streamed_texture_bank_switch(s32 arg0);
extern void streamed_class_request(s32 arg0);
extern void memcard_request_autosave(s32, s32);
extern s32 squad_command_unlock(s32 arg0);
extern void bot_skin_unlock(s32 arg0, s32 arg1);
extern void bot_model_part_unlock(s32 i, s32 mask);
extern s32 shop_item_is_unlocked(s32 *arg0);
extern Struct_unk_26E4 *local_hero_get(s32 arg0);
extern void hero_equip_weapon_slot(void *arg0, s32 arg1);
extern void recent_weapons_try_add_allowed(s32 a0, s32 a1, s32 a2);
extern s32 weapon_get_ammo(s32, s32);
extern s16 weapon_get_max_ammo(s32 arg0, s32 arg1);
extern void weapon_add_ammo(s32, s32, s32);
extern s32 weapon_is_ammoless(s32 arg0);
extern s32 weapon_is_owned(s32, s32);
extern void weapon_give(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void weapon_level_up(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void vendor_weapon_level_up(s32 arg0, s32 arg1);
extern void alpha_mod_add(s32, s32, s32, s32);
extern void omega_mod_unlock(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void special_mod_add(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Buys a vendor entry of type, item and price: takes the price, then by type refills ammo,
   grants a weapon or upgrade, unlocks a gadget or selects an unlocked extra. Returns 0 when it
   cannot be bought. */
s32 vendor_buy_item(s32 *purchase, s32 player_index, s32 variant) {
    Struct_unk_26E4 *hero;
    s32 inventory;
    s32 i;
    s32 max_ammo;
    s32 item_max_ammo;
    s32 price;

    if (!shop_item_is_unlocked(purchase)) {
        return 0;
    }
    if (purchase[0] == 0xC) {
        price = purchase[2];
        player_progress.unk1C += price;
    } else {
        player_progress.bolts -= purchase[2];
    }
    hero = D_0021EDB8;
    if (player_index >= 0) {
        hero = local_hero_get(player_index);
    }
    inventory = D_0021EDB8->inventory;
    if (hero != NULL) {
        inventory = hero->inventory;
    }
    switch (purchase[0]) {
    case 1:
        if (purchase[1] < 0) {
            for (i = 0; i < 20; i++) {
                max_ammo = weapon_get_max_ammo(inventory, i);
                if (weapon_is_owned(inventory, i) && !weapon_is_ammoless(i)) {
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
            hero_equip_weapon_slot(hero, purchase[1]);
            recent_weapons_try_add_allowed(player_index, purchase[1], -1);
        }
        if (purchase[1] == 16) {
            squad_command_unlock(8);
        }
        break;
    case 3:
        weapon_level_up(inventory, purchase[1], 0, 0, 0, 0);
        if (hero != NULL) {
            hero_equip_weapon_slot(hero, purchase[1]);
        }
        break;
    case 4:
        alpha_mod_add(inventory, purchase[1], -1, 0);
        break;
    case 5:
        omega_mod_unlock(inventory, purchase[1], -1, 0);
        break;
    case 6:
        special_mod_add(inventory, purchase[1], -1, 0);
        break;
    case 7:
        vendor_weapon_level_up(inventory, 1);
        break;
    case 8:
    case 9:
        squad_command_unlock(purchase[1]);
        if (purchase[1] == 8 && inventory != 0) {
            weapon_give(inventory, 16, 0, 1, 0);
        }
        break;
    case 10:
        bot_skin_unlock(purchase[1], 3);
        break;
    case 11:
        bot_model_part_unlock(purchase[1], 3);
        break;
    case 12:
        player_progress.unlocked_extras |= 1 << purchase[1];
        if (variant == 0) {
            player_progress.selected_extra = purchase[1];
            streamed_texture_bank_switch(purchase[1]);
        } else if (variant == 1) {
            player_progress.unk34 = purchase[1];
            streamed_class_request(purchase[1]);
        }
        break;
    }
    memcard_request_autosave(0, -1);
    return 1;
}
