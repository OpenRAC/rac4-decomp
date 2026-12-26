#include "common.h"
#include "names/pal/game.h"

typedef struct Type1 Type1;

typedef struct {
    u8 pad[0x64];
    Type1 *f64;
} Type2;

struct Type1 {
    u8 pad[0xAC];
    Type2 *fAC;
    u8 padB0[0xC];
    s16 fBC;
};

typedef struct {
    u8 pad[0x28];
    u8 f28;
    u8 pad29[0x87];
} __attribute__((aligned(16))) WeaponDef;

extern s16 weapon_get_level(s32 arg0, s32 arg1);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern void weapon_set_level(s32 arg0, s32 arg1, s32 arg2);
extern void alpha_mod_add(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s16 weapon_get_max_ammo(s32 arg0, s32 arg1);
extern void weapon_set_ammo(u8 *a0, s32 a1, s32 a2);
extern void weapon_set_upgraded_appearance(Type1 *object, s32 selector, s32 level);

// If entry id of owner is not above 0, sets it to 1, queues the `alpha_mod_add` calls listed for id, then updates object through `weapon_set_upgraded_appearance`.
void weapon_unlock(u8 *owner, s32 id, Type1 *object)
{
    WeaponDef before;
    WeaponDef after;

    if (weapon_get_level((s32)owner, id) > 0) {
        return;
    }
    before = *(WeaponDef *)weapon_def_get(id, 0);
    weapon_set_level((s32)owner, id, 1);
    after = *(WeaponDef *)weapon_def_get(id, 0);
    switch (id) {
    case 1:
        break;
    case 2:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        break;
    case 3:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        break;
    case 4:
        alpha_mod_add(owner, 5, -1, id);
        alpha_mod_add(owner, 5, -1, id);
        break;
    case 5:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        break;
    case 6:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 5, -1, id);
        alpha_mod_add(owner, 5, -1, id);
        break;
    case 7:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 1, -1, id);
        alpha_mod_add(owner, 5, -1, id);
        alpha_mod_add(owner, 5, -1, id);
        break;
    case 15:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        break;
    case 8:
        alpha_mod_add(owner, 2, -1, id);
        alpha_mod_add(owner, 2, -1, id);
        break;
    }
    if (after.f28 != 0) {
        weapon_set_ammo(owner, id, weapon_get_max_ammo((s32)owner, id));
    }
    if (object != NULL) {
        weapon_set_upgraded_appearance(object, id, weapon_get_level((s32)owner, id));
        if (id == 2 && object->fBC == 0x1094 && object->fAC->f64 != NULL) {
            weapon_set_upgraded_appearance(object->fAC->f64, 2, weapon_get_level((s32)owner, 2));
        }
    }
}
