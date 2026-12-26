#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Type3 {
    u8 unk0[0x10];
    s32 f10;
    u8 unk14[0x24 - 0x14];
    f32 f24;
    u8 unk28[0x44 - 0x28];
    u16 f44;
} Type3;

typedef struct Type4 {
    u8 unk0[4];
    void *f4;
    u8 unk8[4];
    void *fC;
} Type4;

typedef struct Type2 {
    u8 unk0[0x24];
    Type3 *f24;
    u8 unk28[0x30 - 0x28];
    u8 f30;
    u8 unk31;
    u16 f32;
    u16 f34;
    u8 unk36[0x38 - 0x36];
    u64 color;
    u8 unk40[0x70 - 0x40];
    f32 scale;
    u8 unk74[0x98 - 0x74];
    s32 f98;
    u8 unk9C[0xAC - 0x9C];
    Type4 *fAC;
    u8 unkB0[0xB8 - 0xB0];
    void *fB8;
    s16 class_id;
} Type2;

typedef struct Type5 {
    u8 unk0[0x674];
    u8 f674;
    u8 unk675[0x67C - 0x675];
    u8 f67C;
    u8 unk67D[0x6C8 - 0x67D];
    Type2 *gun;
    u8 unk6CC[0x750 - 0x6CC];
    s32 f750;
} Type5;

typedef struct Type1 {
    u8 unk0[0x30];
    u8 f30;
    u8 unk31;
    u16 f32;
    u8 unk34[0x38 - 0x34];
    u64 f38;
    u8 unk40[0xAC - 0x40];
    Type5 *pvars;
} Type1;

extern const s32 squad_bot_tool_class_ids[];

extern s32 moby_stop_action(void *object, s32 mode, s32 temporary);
extern s32 moby_start_action(s32 a, s32 lvl, void (*cb)(s32, s32), s32 fa, s32 fc, s32 fb, f32 f);
extern s32 squad_bot_gun_anim_event(void *arg0, s32 arg1);
extern void moby_delete(void *);
extern Type2 *moby_spawn_pal(s32 classId, s32 privateSize);
extern void moby_set_anim_frame(u8 *arg0, s32 arg1, f32 fparg0);
extern void moby_get_rgb(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void moby_set_rgb(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 moby_set_anim_mask_bit(void *object, s32 index, s32 enabled);

/* Switch the object's attached model to the one for type: drop the old one, spawn the new one, copy
 * the owner's colour and fields into it, then enable only the matching part (1..5). */
void squad_bot_set_weapon_model(Type1 *obj, u32 type, s32 animate, s32 force)
{
    Type5 *self;
    s32 classId;
    s32 part;
    s32 i;
    s32 red;
    s32 green;
    s32 blue;

    self = obj->pvars;
    classId = squad_bot_tool_class_ids[type];
    self->f67C = type;
    if (force == 0 && self->gun != 0 && self->gun->class_id == classId) {
        return;
    }
    moby_stop_action(obj, 4, 0);
    if (animate != 0 && moby_start_action((s32)obj, 0xF, (void (*)(s32, s32))squad_bot_gun_anim_event, 0, 0, 0, 0.0f) != 0) {
        return;
    }
    if (self->gun != 0) {
        moby_delete(self->gun);
        self->gun = 0;
    }
    if (type != 0) {
        if (type == 8) {
            self->gun = moby_spawn_pal(0x20FA, 0x260);
            moby_set_anim_frame((u8 *)self->gun, 1, 0.0f);
        } else if (type == 9) {
            self->gun = moby_spawn_pal(0x260A, 0x20);
            moby_set_anim_frame((u8 *)self->gun, 1, 0.0f);
        } else {
            self->gun = moby_spawn_pal(classId, 0);
            self->gun->scale = self->gun->f24->f24 * 1.2f;
        }
        self->gun->f34 &= 0xFFBE;
        self->gun->f34 |= self->gun->f24->f44 & 0x1000;
        self->gun->f98 = self->gun->f24->f10;
        self->gun->f30 = obj->f30;
        self->gun->f32 = obj->f32;
        self->gun->fB8 = obj;
        self->gun->color = obj->f38;
        moby_get_rgb(obj, &red, &green, &blue);
        moby_set_rgb(self->gun, red, green, blue);
    }
    if (type == 8) {
        self->gun->fAC->fC = obj;
    } else if (type == 9) {
        self->gun->fAC->f4 = obj;
    } else if (type == 10) {
        self->gun->f34 |= 2;
    }
    part = 0;
    if (type >= 2 && type <= 4) {
        part = 1;
    } else if (type < 2) {
        part = 5;
    } else if (type == 7) {
        part = 2;
    } else if (type == 6) {
        part = 3;
    } else if (type == 5) {
        part = 4;
    }
    for (i = 1; i < 6; i++) {
        moby_set_anim_mask_bit(obj, i, i == part);
    }
    self->f750 = 0;
    if (self->gun != 0) {
        self->f674 = type;
    } else {
        self->f674 = 0;
    }
}
