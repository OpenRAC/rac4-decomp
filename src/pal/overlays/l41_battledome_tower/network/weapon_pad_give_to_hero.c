#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 kind;
    u8 pad04[0xC];
    s32 id;
} PickupState;

typedef struct {
    u8 pad00[0xAC];
    PickupState *data;
} Pickup;

typedef struct Hero Hero;
typedef struct {
    u8 pad00[0x4C];
    s32 (*getDisplayIndex)(Hero *);
} HeroMethods;

struct Hero {
    u32 id;
    u8 pad04[0x10];
    HeroMethods *methods;
    u8 pad18[0x408 - 0x18];
    s16 field408;
    s16 field40A;
    u8 pad40C[0x266D - 0x40C];
    u8 active;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2F10 - 0x26E8];
    s32 index;
    u8 pad2F14[0x2FB0 - 0x2F14];
    f32 field2FB0;
    s32 field2FB4;
};

typedef struct {
    u8 pad00[4];
    s16 name;
    u8 pad06[0x38 - 6];
    s16 ammoName;
} ItemInfo;

typedef struct {
    u8 pad00[0xA8];
    u8 layout[0x10];
} GameOptions;

extern s32 local_client_index[];
extern GameOptions game_settings;
extern s32 current_level;
extern s32 weapon_pad_first_pickup_record[];
extern s32 weapon_pad_second_pickup_record[];

extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 sound_set_offset_pal(s16, const vu0_q *);
extern s32 pickup_is_barred_for_hero(Hero *);
extern s32 weapon_pad_kind_to_item(s32);
extern s32 weapon_is_owned(u8 *, s32);
extern void hero_give_weapon(Hero *, s32, s32, s32);
extern s16 weapon_get_max_ammo_pal(void *, s32);
extern s16 weapon_get_ammo_pal(u8 *, s32);
extern void weapon_set_ammo_pal(void *, s32, s32);
extern s32 message_request_once_pal(s32, s32, s32);
extern void *func_0054A290__pal(s32, s32);
extern void hud_popup_show_text_id(s32, s32);
extern void hud_popup_show_time_default_mp_menu(s32, s32, s32);
extern s32 message_request_pal(s32, s32, s32, s32, f32, f32, f32, f32);

/* Tells whether a text was already shown on the current level. */
static __inline__ s32 was_shown(const s32 *shown)
{
    s32 level = 1 << ((current_level - 1) % 20);

    return (*shown & level) != 0;
}

/* Gives a player what a pickup holds, one of two boosts or a weapon with its ammunition, and tells about it with a sound and a text. */
void weapon_pad_give_to_hero(Pickup *obj, Hero *player)
{
    PickupState *data = obj->data;
    s32 sound = 1;
    s32 name = -1;
    s32 added = 0;
    s32 item;
    s32 amount;

    if (pickup_is_barred_for_hero(player) != 0) {
        return;
    }
    switch (data->kind) {
    case 1:
        player->field2FB0 = 4.0f;
        player->field40A = 0x3E8;
        sound = 4;
        name = 0x31EF;
        if (player->active) {
            if (!was_shown(weapon_pad_first_pickup_record)) {
                message_request_once_pal(0x2F5F, 0x640, 2);
            } else {
                message_request_pal(0x3342, 0x78D, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
        break;
    case 2:
        player->field2FB4 = 3;
        player->field408 = 0x5DC;
        sound = 2;
        name = 0x31F0;
        if (player->active) {
            if (!was_shown(weapon_pad_second_pickup_record)) {
                message_request_once_pal(0x2F60, 0x641, 2);
            } else {
                message_request_pal(0x3343, 0x78E, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
        break;
    case 3:
    case 4:
        item = weapon_pad_kind_to_item(data->id);
        if (player->active && item == 17) {
            if (!game_settings.layout[player->index])
                message_request_once_pal(0x2F54, 0x635, 2);
            else
                message_request_once_pal(0x2F55, 0x636, 2);
        }
        if (!(u8)weapon_is_owned(player->inventory, item)) {
            hero_give_weapon(player, item, 0, -1);
            name = ((const ItemInfo *)func_0054A290__pal(item, 0))->name;
            if (player->active && item != 17)
                message_request_once_pal(0x333F, 0x78A, 2);
        } else {
            amount = weapon_get_max_ammo_pal(player->inventory, item);
            added = amount - weapon_get_ammo_pal(player->inventory, item);
            if (added > 0) {
                weapon_set_ammo_pal(player->inventory, item, amount);
                name = ((const ItemInfo *)func_0054A290__pal(item, 0))->ammoName;
                if (player->active)
                    message_request_once_pal(0x2988, 0x2FF, 2);
            }
        }
        sound = 3;
        break;
    }
    if ((player->id >> 28) == local_client_index[0]) {
        s16 handle = sound_play_moby_pal(sound, 0, obj);
        u64 xy = vu0_xy_zero();
        u64 zw = vu0_zw_const(0x3F000000);
        vu0_q offset = vu0_pack(xy, zw); /* (0, 0, 0.5, 0) */

        sound_set_offset_pal(handle, &offset);
    }
    if (player->active && name != -1) {
        if (added > 0) {
            hud_popup_show_time_default_mp_menu(player->methods->getDisplayIndex(player), name, added);
        } else {
            hud_popup_show_text_id(player->methods->getDisplayIndex(player), name);
        }
    }
}
