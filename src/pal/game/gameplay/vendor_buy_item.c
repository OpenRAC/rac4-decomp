#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 kind;
    s32 x4;
    s32 x8;
} Msg;

typedef struct {
    s32 x0;
    u8 pad4[0xE];
    u16 x12;
    u8 pad14[4];
    s32 x18;
    u16 x1C;
    u8 pad1E[0x16];
    u16 x34;
} Bank;

typedef struct {
    u8 pad0[0x26E4];
    void *x26E4;
} Player;

extern Bank player_progress;
extern Player *D_0021EE38;

extern s32 shop_item_is_unlocked(Msg *);
extern Player *local_hero_get_pal(s32);
extern s32 weapon_get_max_ammo_pal(void *, s32);
extern s32 weapon_is_owned(void *, s32);
extern s32 weapon_is_ammoless(s32);
extern s32 weapon_get_ammo_pal(void *, s32);
extern void weapon_add_ammo(void *, s32, s32);
extern void weapon_give(void *, s32, s32, s32, s32);
extern void hero_equip_weapon_slot(Player *, s32);
extern void recent_weapons_try_add_allowed(s32, s32, s32);
extern void squad_command_unlock(s32);
extern void weapon_level_up(void *, s32, s32, s32, s32, s32);
extern void alpha_mod_add_pal(void *, s32, s32, s32);
extern void omega_mod_unlock(void *, s32, s32, s32);
extern void special_mod_add(void *, s32, s32, s32);
extern void vendor_weapon_level_up(void *, s32);
extern void bot_skin_unlock(s32, s32);
extern void bot_model_part_unlock(s32, s32);
extern void streamed_texture_bank_switch(s32);
extern void streamed_class_request(s32);
extern s32 memcard_request_autosave(s32, s32);

static inline void add_x1C(s32 v) {
    player_progress.x1C += v;
}

/* Buys a vendor entry of type, item and price: takes the price, then by type refills ammo,
   grants a weapon or upgrade, unlocks a gadget or selects an unlocked extra. Returns 0 when it
   cannot be bought. */
s32 vendor_buy_item(Msg *msg, s32 who, s32 mode) {
    Player *pl;
    void *inv;

    if (shop_item_is_unlocked(msg) == 0) {
        return 0;
    }
    if (msg->kind == 0xC) {
        add_x1C(msg->x8);
    } else {
        player_progress.x0 -= msg->x8;
    }
    pl = D_0021EE38;
    if (who >= 0) {
        pl = local_hero_get_pal(who);
    }
    inv = D_0021EE38->x26E4;
    if (pl != NULL) {
        inv = pl->x26E4;
    }
    switch (msg->kind) {
    case 1:
        if (msg->x4 < 0) {
            s32 i;
            s32 n;

            for (i = 0; i < 20; i++) {
                n = weapon_get_max_ammo_pal(inv, i);
                if (weapon_is_owned(inv, i) != 0 && weapon_is_ammoless(i) == 0) {
                    if (weapon_get_ammo_pal(inv, i) < n) {
                        weapon_add_ammo(inv, i, n - weapon_get_ammo_pal(inv, i));
                    }
                }
            }
        } else {
            s32 n;

            n = weapon_get_max_ammo_pal(inv, msg->x4);
            weapon_add_ammo(inv, msg->x4, n - weapon_get_ammo_pal(inv, msg->x4));
        }
        break;
    case 2:
        weapon_give(inv, msg->x4, 0, 1, 1);
        if (pl != NULL) {
            hero_equip_weapon_slot(pl, msg->x4);
            recent_weapons_try_add_allowed(who, msg->x4, -1);
        }
        if (msg->x4 == 0x10) {
            squad_command_unlock(8);
        }
        break;
    case 3:
        weapon_level_up(inv, msg->x4, 0, 0, 0, 0);
        if (pl != NULL) {
            hero_equip_weapon_slot(pl, msg->x4);
        }
        break;
    case 4:
        alpha_mod_add_pal(inv, msg->x4, -1, 0);
        break;
    case 5:
        omega_mod_unlock(inv, msg->x4, -1, 0);
        break;
    case 6:
        special_mod_add(inv, msg->x4, -1, 0);
        break;
    case 7:
        vendor_weapon_level_up(inv, 1);
        break;
    case 8:
    case 9:
        squad_command_unlock(msg->x4);
        if (msg->x4 == 8 && inv != NULL) {
            weapon_give(inv, 0x10, 0, 1, 0);
        }
        break;
    case 10:
        bot_skin_unlock(msg->x4, 3);
        break;
    case 11:
        bot_model_part_unlock(msg->x4, 3);
        break;
    case 12:
        player_progress.x18 |= 1 << msg->x4;
        if (mode == 0) {
            player_progress.x12 = msg->x4;
            streamed_texture_bank_switch(msg->x4);
        } else if (mode == 1) {
            player_progress.x34 = msg->x4;
            streamed_class_request(msg->x4);
        }
        break;
    }
    memcard_request_autosave(0, -1);
    return 1;
}
