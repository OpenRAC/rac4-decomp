#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x26E4];
    u8 *unk26E4;
} Type1;

typedef struct {
    s32 weapon_id;
    void *weapon_moby;
} WeaponPickupVars;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0xAC - 0x20];
    WeaponPickupVars *fAC;
} Type3;

typedef struct {
    u8 pad0[0x20];
    s16 f20;
} Type4;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[0x24 - 0xD];
    f32 f24;
} Type5;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x24 - 0x20];
    Type5 *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    s16 f74;
    u8 pad76[0xB8 - 0x76];
    Type3 *fB8;
    u8 padBC[0xF4 - 0xBC];
    f32 fF4;
} Type6;

extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_owned_ntsc(u8 *a0, s32 a1);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 weapon_pickup_choose_random_weapon(void);
extern s32 func_L01_004B1C10(void *arg0);
extern Type6 *moby_spawn_pal(s32 classId, s32 privateSize);
extern void moby_set_anim(Type6 *object, s32 index, s32 mode, f32 frame);
extern void moby_update_bounds(void *object);

/* Keeps or re-picks the slot, spawns its class, copies self's quadword at 0x10, stores the object in fAC->f4; returns 1, or 0 on failure. */
s32 weapon_pickup_spawn_weapon_model(Type3 *self)
{
    WeaponPickupVars *data = self->fAC;
    Type1 *player = local_hero_get(0);
    s16 classId;
    Type6 *object;

    if (weapon_is_owned_ntsc(player->unk26E4, data->weapon_id) == 0 || data->weapon_id == 0) {
        data->weapon_id = weapon_pickup_choose_random_weapon();
        if (data->weapon_id == 0) {
            return 0;
        }
    }
    classId = ((Type4 *)weapon_def_get(data->weapon_id, 0))->f20;
    if (classId == -1) {
        return 0;
    }
    object = moby_spawn_pal(classId, 0);
    if (object == 0) {
        return 0;
    }
    object->f31 = 1;
    object->f30 = 0;
    object->f32 = 0x40;
    object->f34 |= 2;
    object->f74 = func_L01_004B1C10(object);
    object->fB8 = self;
    object->f10 = self->f10;
    object->fF4 = -1.5707964f;
    object->f70 = object->f24->f24 + object->f24->f24;
    if (object->f24->fC >= 2) {
        moby_set_anim(object, 1, 0, 0.0f);
    }
    moby_update_bounds(object);
    data->weapon_moby = object;
    return 1;
}
