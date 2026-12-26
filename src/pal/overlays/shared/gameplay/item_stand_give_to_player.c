#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 id;
    u8 pad04[4];
    s16 amount;
    u8 pad0A[0xE];
    f32 elapsed;
    f32 duration;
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
    u8 pad18[0x25D4 - 0x18];
    s32 field25D4;
    u8 pad25D8[0x266D - 0x25D8];
    u8 active;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2F10 - 0x2E24];
    s32 index;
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
extern s32 is_multiplayer;

extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern s32 item_stand_has_item(void *);
extern s32 item_stand_get_weapon_id(s32);
extern s32 weapon_is_owned_ntsc(u8 *, s32);
extern void hero_give_weapon(Hero *, s32, s32, s32);
extern s16 weapon_get_max_ammo(void *, s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern void weapon_set_ammo(void *, s32, s32);
extern s32 message_request_once_pal(s32, s32, s32);
extern void *weapon_def_get(s32, s32);
extern void hud_popup_show_text_id_ntsc(s32, s32);
extern void hud_popup_show_time_default_mp_menu(s32, s32, s32);
extern s32 item_stand_is_empty(void *);

/* A valid player triggers the pickup. Only raise the amount to the
 * requested level, and distinguish a new item from an ammo refill. */
s32 item_stand_give_to_player(Pickup *obj, Hero *player)
{
    PickupState *data = obj->data;
    s32 item, amount, added;
    u8 owned;

    data->duration = 30.0f;
    data->elapsed = 0.0f;
    if (player && player->health > 0.0f && player->field25D4 != 20) {
        if ((player->id >> 28) == local_client_index[0]) {
            s16 sound = sound_play_moby(1, 0, obj);
            u64 xy = vu0_xy_zero();
            u64 zw = vu0_zw_const(0x3F000000);
            vu0_q offset = vu0_pack(xy, zw); /* (0, 0, 0.5, 0) */
            sound_set_offset(sound, &offset);
        }

        if (item_stand_has_item(obj)) {
            amount = data->amount;
            item = item_stand_get_weapon_id(data->id);
            if (item) {
                added = 0;
                owned = weapon_is_owned_ntsc(player->inventory, item);
                hero_give_weapon(player, item, 0, -1);

                if (amount == -1)
                    amount = weapon_get_max_ammo(player->inventory, item);
                if (weapon_get_ammo(player->inventory, item) < amount) {
                    added = amount - weapon_get_ammo(player->inventory, item);
                    weapon_set_ammo(player->inventory, item, amount);
                }

                if (player->active && is_multiplayer == 1) {
                    if (item == 17) {
                        if (!game_settings.layout[player->index])
                            message_request_once_pal(0x2F54, 0x635, 2);
                        else
                            message_request_once_pal(0x2F55, 0x636, 2);
                    }

                    if (!owned) {
                        s32 display = player->methods->getDisplayIndex(player);
                        const ItemInfo *info = weapon_def_get(item, 0);
                        hud_popup_show_text_id_ntsc(display, info->name);
                        if (item != 17)
                            message_request_once_pal(0x333F, 0x78A, 2);
                    } else if (added > 0) {
                        const ItemInfo *info = weapon_def_get(item, 0);
                        s32 name = info->ammoName;
                        if (name) {
                            hud_popup_show_time_default_mp_menu(player->methods->getDisplayIndex(player), name, added);
                            message_request_once_pal(0x2988, 0x2FF, 2);
                        }
                    }
                }
            }
        } else {
            item_stand_is_empty(obj);
        }
        return 1;
    }
    return 0;
}
