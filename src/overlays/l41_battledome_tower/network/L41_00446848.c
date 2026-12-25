#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern s32 D_00172170[];
extern GameOptions D_00171D38;
extern s32 current_level;
extern s32 D_001F5F08[];
extern s32 D_001F5F14[];

extern s32 sound_play_moby(s32, s32, void *);
extern s32 sound_set_offset(s16, const vu0_q *);
extern s32 func_L41_004464B8(Hero *);
extern s32 func_L41_00446418(s32);
extern s32 func_00548DA0(u8 *, s32);
extern void func_00522AF8(Hero *, s32, s32, s32);
extern s16 weapon_get_max_ammo(void *, s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern void weapon_set_ammo(void *, s32, s32);
extern s32 message_request_once(s32, s32, s32);
extern void *weapon_def_get(s32, s32);
extern void func_00496CB0(s32, s32);
extern void func_L00_0061E5A0(s32, s32, s32);
extern s32 message_request(s32, s32, s32, s32, f32, f32, f32, f32);

/* Tells whether a text was already shown on the current level. */
static __inline__ s32 was_shown(const s32 *shown)
{
    s32 level = 1 << ((current_level - 1) % 20);

    return (*shown & level) != 0;
}

/* Gives a player what a pickup holds, one of two boosts or a weapon with its ammunition, and tells about it with a sound and a text. */
void func_L41_00446848(Pickup *obj, Hero *player)
{
    PickupState *data = obj->data;
    s32 sound = 1;
    s32 name = -1;
    s32 added = 0;
    s32 item;
    s32 amount;

    if (func_L41_004464B8(player) != 0) {
        return;
    }
    switch (data->kind) {
    case 1:
        player->field2FB0 = 4.0f;
        player->field40A = 0x4B0;
        sound = 4;
        name = 0x31EF;
        if (player->active) {
            if (!was_shown(D_001F5F08)) {
                message_request_once(0x2F5F, 0x640, 2);
            } else {
                message_request(0x3342, 0x78D, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
        break;
    case 2:
        player->field2FB4 = 3;
        player->field408 = 0x708;
        sound = 2;
        name = 0x31F0;
        if (player->active) {
            if (!was_shown(D_001F5F14)) {
                message_request_once(0x2F60, 0x641, 2);
            } else {
                message_request(0x3343, 0x78E, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
            }
        }
        break;
    case 3:
    case 4:
        item = func_L41_00446418(data->id);
        if (player->active && item == 17) {
            if (!D_00171D38.layout[player->index])
                message_request_once(0x2F54, 0x635, 2);
            else
                message_request_once(0x2F55, 0x636, 2);
        }
        if (!(u8)func_00548DA0(player->inventory, item)) {
            func_00522AF8(player, item, 0, -1);
            name = ((const ItemInfo *)weapon_def_get(item, 0))->name;
            if (player->active && item != 17)
                message_request_once(0x333F, 0x78A, 2);
        } else {
            amount = weapon_get_max_ammo(player->inventory, item);
            added = amount - weapon_get_ammo(player->inventory, item);
            if (added > 0) {
                weapon_set_ammo(player->inventory, item, amount);
                name = ((const ItemInfo *)weapon_def_get(item, 0))->ammoName;
                if (player->active)
                    message_request_once(0x2988, 0x2FF, 2);
            }
        }
        sound = 3;
        break;
    }
    if ((player->id >> 28) == D_00172170[0]) {
        s16 handle = sound_play_moby(sound, 0, obj);
        u64 xy = vu0_xy_zero();
        u64 zw = vu0_zw_const(0x3F000000);
        vu0_q offset = vu0_pack(xy, zw); /* (0, 0, 0.5, 0) */

        sound_set_offset(handle, &offset);
    }
    if (player->active && name != -1) {
        if (added > 0) {
            func_L00_0061E5A0(player->methods->getDisplayIndex(player), name, added);
        } else {
            func_00496CB0(player->methods->getDisplayIndex(player), name);
        }
    }
}
