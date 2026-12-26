#include "common.h"
#include "names/levels.h"

typedef struct MobyClass {
    u8 pad0[0x24];
    f32 unk24;
} MobyClass;

typedef struct M_004484C8 {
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
} M_004484C8;

typedef struct WeaponPadPvars {
    u8 pad0[0x10];
    s32 item;
    u8 pad14[0x18 - 0x14];
    M_004484C8 *stand_moby;
    M_004484C8 *weapon_model;
} WeaponPadPvars;

typedef struct W_004484C8 {
    u8 pad0[0x33C];
    M_004484C8 *weapon_model;
} W_004484C8;

typedef struct Moby {
    u8 pad0[0xAC];
    WeaponPadPvars *pvars;
} Moby;

extern s32 func_00446418(s32);
extern M_004484C8 *func_L00_005DD000(s32, s32);
extern void func_L00_005DD4A0(M_004484C8 *);
extern void func_L00_005EEA48(M_004484C8 *, M_004484C8 *, s32, s32);
extern void func_L00_005F1180(M_004484C8 *, M_004484C8 *);
extern void func_L00_007011A8(M_004484C8 *, s32, s32);

/* Creates the pad's display moby (class 0x210B) for its item and attaches it to a linked class
   0x2106 moby, replacing any earlier one. */
void weapon_pad_create_display(Moby *pad) {
    WeaponPadPvars *pvars;
    M_004484C8 *target;
    M_004484C8 *display;
    W_004484C8 *w;
    s32 item_id;

    pvars = pad->pvars;
    target = pvars->stand_moby;
    if (target == NULL) {
        return;
    }
    item_id = func_00446418(pvars->item);
    if (item_id == 0) {
        return;
    }
    if (target->class_id == 0x2106) {
        if (pvars->weapon_model != NULL) {
            func_L00_005DD4A0(pvars->weapon_model);
        }
        pvars->weapon_model = func_L00_005DD000(0x210B, 0);
        if (pvars->weapon_model != NULL) {
            pvars->weapon_model->unk64 = 0;
            pvars->weapon_model->unk65 = 10;
            func_L00_005F1180(pvars->weapon_model, target);
            pvars->weapon_model->unk38 = target->unk38;
            w = target->pvars;
            if (w != NULL) {
                w->weapon_model = pvars->weapon_model;
            }
            display = pvars->weapon_model;
            display->unk70 = display->class_data->unk24 * 1.6500001f;
            func_L00_005EEA48(target, pvars->weapon_model, 1, 0);
        }
    }
    func_L00_007011A8(target, item_id, 0);
}
