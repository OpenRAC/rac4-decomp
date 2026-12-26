#include "moby_lifecycle.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct MobyClass {
    u8 pad0[6];
    u8 unk6;
    u8 pad7[7];
    u8 unkE;
    u8 unkF;
    s32 collision_data;
    u8 pad14[0x10];
    f32 scale;
    u8 pad28[0x18];
    s32 unk40;
} MobyClass;

typedef struct Type0 {
    u8 pad0[0x22];
    u8 class_slot;
    u8 pad23;
    MobyClass *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0x20];
    u8 unk56;
    u8 pad57[9];
    s32 unk60;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 pad67[9];
    f32 scale;
    u8 pad74[2];
    u8 unk76;
    u8 unk77;
    f32 unk78;
    f32 unk7C;
    u8 pad80[0x18];
    s32 collision_data;
    u8 pad9C[0x20];
    s16 class_id;
} Type0;

extern u8 moby_class_slot_short[];
extern MobyClass *extra_class_data_short[];
void moby_set_anim_frame(Type0 *, s32, f32);
void moby_update_bounds(Type0 *);

/* Changes a moby's class, taking the new class's animation, scale and flags; returns 0 if it
   already has that class. */
s32 moby_change_class(Type0 *moby, s32 class_id) {
    MobyClass *t;
    MobyClass *t2;

    if (moby->class_id == class_id) {
        return 0;
    }
    moby->class_id = class_id;
    moby->class_slot = moby_class_slot_short[(s16)class_id];
    moby->class_data = extra_class_data_short[moby->class_slot];
    moby_set_anim_frame(moby, 0, 0.0f);
    t = moby->class_data;
    moby->unk64 = t->unkE;
    moby->unk65 = 0xFF;
    moby->scale = t->scale;
    if (moby->collision_data != 0) {
        moby->collision_data = t->collision_data;
    }
    moby->unk56 = 0xFF;
    t2 = moby->class_data;
    if (t2 != 0) {
        if (t2->unk40 != 0) {
            moby->mode_flags |= 0x10;
            moby->unk60 = t2->unk40;
        }
        if (moby->class_data->unkF == 0) {
            moby->mode_flags &= ~0x400;
        } else {
            moby->unk76 = 0x18;
            moby->unk78 = 0.0f;
            moby->mode_flags |= 0x400;
            moby->unk7C = 0.0f;
            moby->unk77 = 0;
        }
        if (moby->class_data->unk6 != 0) {
            moby->unk66 = 0x18;
        }
    }
    moby_update_bounds(moby);
    return 1;
}
