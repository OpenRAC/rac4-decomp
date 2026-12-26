#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct MobyClass {
    u8 pad0[6];
    u8 f6;
    u8 pad7[7];
    u8 fE;
    u8 fF;
    s32 collision;
    u8 pad14[0x2C];
    s32 tint_color;
} MobyClass;

typedef struct Moby {
    u8 pad0[0x22];
    u8 class_slot;
    u8 pad23;
    MobyClass *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0x20];
    u8 bounds_anim_id;
    u8 pad57[7];
    u8 f5E;
    u8 pad5F;
    s32 tint_color;
    u8 f64;
    u8 f65;
    u8 f66;
    u8 pad67[9];
    u8 f70;
    u8 pad71[5];
    u8 f76;
    u8 pad77[5];
    s32 f7C;
    u8 pad80[0x18];
    s32 collision;
    u8 pad9C[0x20];
    s16 class_id;
} Moby;

extern u8 moby_class_slot_table_short[];
extern MobyClass *moby_class_defs[];
extern void func_L00_005E4118(Moby *);
extern void moby_class_copy_sequences(s32 to, s32 from, s32 copy_extra);
extern void func_L00_005E7538(void *, s32, f32);

/* Sets the entry's definition index and reloads its derived fields. */
s32 moby_change_class_level(Moby *self, s32 arg1, s32 arg2) {
    if (self->class_id == arg1) {
        return 0;
    }
    self->class_id = arg1;
    self->class_slot = moby_class_slot_table_short[(s16)arg1];
    self->class_data = moby_class_defs[self->class_slot];
    self->bounds_anim_id = 0xFF;
    moby_class_copy_sequences(arg1, arg2, 0);
    func_L00_005E7538(self, 0, 0.0f);
    self->f64 = self->class_data->fE;
    self->f65 = 0xFF;
    if (self->collision != 0) {
        self->collision = self->class_data->collision;
    }
    if (self->class_data != NULL) {
        if (self->class_data->tint_color != 0) {
            self->mode_flags |= 0x10;
            self->tint_color = self->class_data->tint_color;
        } else {
            self->tint_color = 0;
            self->mode_flags &= 0xFFEF;
        }
        if (self->class_data->fF != 0) {
            self->f76 = 0x18;
            self->mode_flags |= 0x400;
        } else {
            self->f76 = 0;
            self->mode_flags &= 0xFBFF;
            self->f7C = 0;
        }
        if (self->class_data->f6 != 0) {
            self->f66 = 0x18;
        } else {
            self->f66 = 0;
        }
    }
    func_L00_005E4118(self);
    return 1;
}
