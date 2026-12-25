#include "common.h"
#include "vu0.h"
#include "names/game.h"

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

extern s32 D_00172170[];
extern GameOptions D_00171D38;
extern s32 D_0021E694;

extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern s32 func_L41_0043A328(void *);
extern s32 func_L41_0043A5A8(s32);
extern s32 func_00548DA0(u8 *, s32);
extern void func_00522AF8(Hero *, s32, s32, s32);
extern s16 weapon_get_max_ammo(void *, s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern void weapon_set_ammo(void *, s32, s32);
extern s32 message_request_once(s32, s32, s32);
extern void *weapon_def_get(s32, s32);
extern void func_00496CB0(s32, s32);
extern void func_L00_0061E5A0(s32, s32, s32);
extern s32 func_L41_0043A338(void *);

/* A valid player triggers the pickup. Only raise the amount to the
 * requested level, and distinguish a new item from an ammo refill. */
s32 func_L41_0043BB28(Pickup *obj, Hero *player)
{
    PickupState *data = obj->data;
    s32 item, amount, added;
    u8 owned;

    data->duration = 30.0f;
    data->elapsed = 0.0f;
    if (player && player->health > 0.0f && player->field25D4 != 20) {
        if ((player->id >> 28) == D_00172170[0]) {
            s16 sound = sound_play_moby(1, 0, obj);
            u64 xy = vu0_xy_zero();
            u64 zw = vu0_zw_const(0x3F000000);
            vu0_q offset = vu0_pack(xy, zw); /* (0, 0, 0.5, 0) */
            sound_set_offset(sound, &offset);
        }

        if (func_L41_0043A328(obj)) {
            amount = data->amount;
            item = func_L41_0043A5A8(data->id);
            if (item) {
                added = 0;
                owned = func_00548DA0(player->inventory, item);
                func_00522AF8(player, item, 0, -1);

                if (amount == -1)
                    amount = weapon_get_max_ammo(player->inventory, item);
                if (weapon_get_ammo(player->inventory, item) < amount) {
                    added = amount - weapon_get_ammo(player->inventory, item);
                    weapon_set_ammo(player->inventory, item, amount);
                }

                if (player->active && D_0021E694 == 1) {
                    if (item == 17) {
                        if (!D_00171D38.layout[player->index])
                            message_request_once(0x2F54, 0x635, 2);
                        else
                            message_request_once(0x2F55, 0x636, 2);
                    }

                    if (!owned) {
                        s32 display = player->methods->getDisplayIndex(player);
                        const ItemInfo *info = weapon_def_get(item, 0);
                        func_00496CB0(display, info->name);
                        if (item != 17)
                            message_request_once(0x333F, 0x78A, 2);
                    } else if (added > 0) {
                        const ItemInfo *info = weapon_def_get(item, 0);
                        s32 name = info->ammoName;
                        if (name) {
                            func_L00_0061E5A0(player->methods->getDisplayIndex(player), name, added);
                            message_request_once(0x2988, 0x2FF, 2);
                        }
                    }
                }
            }
        } else {
            func_L41_0043A338(obj);
        }
        return 1;
    }
    return 0;
}
