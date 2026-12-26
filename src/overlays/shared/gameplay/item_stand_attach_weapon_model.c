#include "common.h"
#include "names/levels.h"

typedef struct MobyClass {
    u8 pad0[0x24];
    f32 unk24;
} MobyClass;

typedef struct M_0043A858 {
    u8 pad0[0x24];
    MobyClass *class_data;
    u8 pad28[0x38 - 0x28];
    s64 unk38;
    u8 pad40[0x64 - 0x40];
    u8 unk64;
    u8 unk65;
    u8 pad66[0x70 - 0x66];
    f32 unk70;
    u8 pad74[0xAC - 0x74];
    void *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
} M_0043A858;

typedef struct ItemStandPvars {
    s32 item_key;
    M_0043A858 *stand_moby;
    u8 pad8[0x20 - 0x8];
    M_0043A858 *weapon_model;
    u8 pad24[0x40 - 0x24];
    f32 unk40;
} ItemStandPvars;

typedef struct W_0043A858 {
    u8 pad0[0x33C];
    M_0043A858 *weapon_model;
} W_0043A858;

typedef struct Moby {
    u8 pad0[0xAC];
    ItemStandPvars *pvars;
} Moby;

extern M_0043A858 *func_L00_005DD000(s32, s32);
extern void func_L00_005EEA48(M_0043A858 *, M_0043A858 *, s32, s32);
extern void func_L00_005F1180(M_0043A858 *, M_0043A858 *);
extern void func_L00_007011A8(M_0043A858 *, s32, s32);
extern s32 item_stand_is_empty(Moby *);
extern s32 item_stand_get_weapon_id(s32);

/* Looks up an id from the pvars, attaches a new moby of class 0x210B to a linked class 0x2106
   moby (probably its weapon model) and applies the id to that moby. */
void item_stand_attach_weapon_model(Moby *moby) {
    ItemStandPvars *pvars;
    M_0043A858 *target;
    M_0043A858 *attachment;
    W_0043A858 *w;
    s32 item_id;

    pvars = moby->pvars;
    target = pvars->stand_moby;
    if (item_stand_is_empty(moby) != 0 || target == NULL) {
        return;
    }
    item_id = item_stand_get_weapon_id(pvars->item_key);
    if (item_id == 0) {
        return;
    }
    if (target->class_id == 0x2106) {
        pvars->weapon_model = func_L00_005DD000(0x210B, 0);
        if (pvars->weapon_model != NULL) {
            func_L00_005F1180(pvars->weapon_model, target);
            pvars->weapon_model->unk38 = target->unk38;
            pvars->weapon_model->unk64 = 0;
            pvars->weapon_model->unk65 = 10;
            w = target->pvars;
            if (w != NULL) {
                w->weapon_model = pvars->weapon_model;
            }
            attachment = pvars->weapon_model;
            attachment->unk70 = attachment->class_data->unk24 * (2.0f * pvars->unk40 * 1.375f);
            func_L00_005EEA48(target, pvars->weapon_model, 1, 0);
        }
    }
    func_L00_007011A8(target, item_id, 0);
}
